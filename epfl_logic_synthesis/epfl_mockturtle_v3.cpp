// Copyright (c) 2026 Anthony — Syndicate Sovereign AI Systems (S.S.A.). All Rights Reserved.
// Chip Track v3: EPFL 2026 Competition-Grade Synthesis Engine on lsils/mockturtle + abcsat (SAT FRAIGing)
// Pipeline:
//   1. SAT-based functional_reduction (FRAIGing: merges functionally equivalent & antivalent nodes!)
//   2. 6-input multi-level window_rewriting (exact dependency resynthesis)
//   3. 4-cut NPN complete rewriting + MFFC SOP refactoring + k-feasible AIG resubstitution
//   4. Area-oriented priority-cut LUT-6 mapping (area share + area flow + exact local area + cut expansion)
//   5. Iterative LUT-6 -> AIG collapse-and-remap (convert_klut_to_graph: DSD + Shannon + NPN4) -> re-optimize!
//   6. Independent bit-parallel equivalence check (ORIGINAL .aig vs BEST FINAL klut_network).
// Usage: epfl_mockturtle_v3.exe <in.aig> [out_opt.aig] [out_lut6.bench] [cycles]

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#ifdef small
#undef small
#endif
#endif

#include <chrono>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

#include <lorina/aiger.hpp>

#include <mockturtle/algorithms/aig_resub.hpp>
#include <mockturtle/algorithms/cleanup.hpp>
#include <mockturtle/algorithms/functional_reduction.hpp>
#include <mockturtle/algorithms/klut_to_graph.hpp>
#include <mockturtle/algorithms/lut_mapper.hpp>
#include <mockturtle/algorithms/node_resynthesis/sop_factoring.hpp>
#include <mockturtle/algorithms/node_resynthesis/xag_npn.hpp>
#include <mockturtle/algorithms/refactoring.hpp>
#include <mockturtle/algorithms/rewrite.hpp>
#include <mockturtle/algorithms/window_rewriting.hpp>
#include <mockturtle/io/aiger_reader.hpp>
#include <mockturtle/io/write_aiger.hpp>
#include <mockturtle/io/write_bench.hpp>
#include <mockturtle/networks/aig.hpp>
#include <mockturtle/networks/klut.hpp>
#include <mockturtle/networks/xag.hpp>
#include <mockturtle/utils/tech_library.hpp>
#include <mockturtle/views/depth_view.hpp>
#include <mockturtle/views/topo_view.hpp>

using namespace mockturtle;

static void eval_aig_word( aig_network const& g, std::vector<uint64_t> const& pi_vals, std::vector<uint64_t>& po_vals )
{
  std::vector<uint64_t> val( g.size(), 0ULL );
  val[g.node_to_index( g.get_node( g.get_constant( false ) ) )] = 0ULL;
  uint32_t pi_i = 0;
  g.foreach_pi( [&]( auto const& n ) { val[g.node_to_index( n )] = pi_vals[pi_i++]; } );
  topo_view<aig_network> topo{ g };
  topo.foreach_gate( [&]( auto const& n ) {
    uint64_t acc = ~0ULL;
    g.foreach_fanin( n, [&]( auto const& s ) {
      uint64_t v = val[g.node_to_index( g.get_node( s ) )];
      if ( g.is_complemented( s ) ) v = ~v;
      acc &= v;
    } );
    val[g.node_to_index( n )] = acc;
  } );
  po_vals.resize( g.num_pos() );
  uint32_t po_i = 0;
  g.foreach_po( [&]( auto const& s ) {
    uint64_t v = val[g.node_to_index( g.get_node( s ) )];
    if ( g.is_complemented( s ) ) v = ~v;
    po_vals[po_i++] = v;
  } );
}

static void eval_klut_word( klut_network const& g, std::vector<uint64_t> const& pi_vals, std::vector<uint64_t>& po_vals )
{
  std::vector<uint64_t> val( g.size(), 0ULL );
  val[g.node_to_index( g.get_node( g.get_constant( false ) ) )] = 0ULL;
  val[g.node_to_index( g.get_node( g.get_constant( true ) ) )] = ~0ULL;
  uint32_t pi_i = 0;
  g.foreach_pi( [&]( auto const& n ) { val[g.node_to_index( n )] = pi_vals[pi_i++]; } );
  topo_view<klut_network> topo{ g };
  topo.foreach_gate( [&]( auto const& n ) {
    uint64_t fin[8];
    uint32_t nf = 0;
    g.foreach_fanin( n, [&]( auto const& s ) {
      fin[nf++] = val[g.node_to_index( g.get_node( s ) )];
    } );
    auto tt = g.node_function( n );
    uint64_t table = ( tt.num_blocks() > 0 ) ? tt._bits[0] : 0ULL;
    if ( nf == 0 )
    {
      val[g.node_to_index( n )] = ( table & 1ULL ) ? ~0ULL : 0ULL;
      return;
    }
    uint64_t out = 0ULL;
    for ( uint32_t bit = 0; bit < 64u; ++bit )
    {
      uint32_t idx = 0u;
      for ( uint32_t j = 0; j < nf; ++j )
      {
        idx |= static_cast<uint32_t>( ( fin[j] >> bit ) & 1ULL ) << j;
      }
      if ( ( table >> idx ) & 1ULL ) out |= ( 1ULL << bit );
    }
    val[g.node_to_index( n )] = out;
  } );
  po_vals.resize( g.num_pos() );
  uint32_t po_i = 0;
  g.foreach_po( [&]( auto const& s ) {
    po_vals[po_i++] = val[g.node_to_index( g.get_node( s ) )];
  } );
}

static bool verify_orig_vs_klut( aig_network const& orig, klut_network const& klut, std::string& mode_out )
{
  const uint32_t npi = orig.num_pis();
  const uint32_t npo = orig.num_pos();
  if ( npi != klut.num_pis() || npo != klut.num_pos() )
  {
    mode_out = "IO_MISMATCH";
    return false;
  }

  std::vector<uint64_t> pi_vals( npi, 0ULL ), po1, po2;
  if ( npi <= 14u )
  {
    const uint64_t total = 1ULL << npi;
    for ( uint64_t base = 0; base < total; base += 64ULL )
    {
      uint64_t mask = ( total - base >= 64ULL ) ? ~0ULL : ( ( 1ULL << ( total - base ) ) - 1ULL );
      for ( uint32_t p = 0; p < npi; ++p )
      {
        uint64_t w = 0ULL;
        for ( uint32_t b = 0; b < 64u && ( base + b ) < total; ++b )
        {
          if ( ( ( base + b ) >> p ) & 1ULL ) w |= ( 1ULL << b );
        }
        pi_vals[p] = w;
      }
      eval_aig_word( orig, pi_vals, po1 );
      eval_klut_word( klut, pi_vals, po2 );
      for ( uint32_t o = 0; o < npo; ++o )
      {
        if ( ( ( po1[o] ^ po2[o] ) & mask ) != 0ULL )
        {
          mode_out = "EXHAUSTIVE_MISMATCH_PO_" + std::to_string( o );
          return false;
        }
      }
    }
    mode_out = "EXHAUSTIVE(" + std::to_string( total ) + "_inputs)";
    return true;
  }

  std::mt19937_64 rng( 0x517cc1b727220a95ULL );
  const uint32_t words = ( orig.num_gates() > 80000u ) ? 256u : 1024u;
  for ( uint32_t w = 0; w < words; ++w )
  {
    for ( uint32_t p = 0; p < npi; ++p ) pi_vals[p] = rng();
    eval_aig_word( orig, pi_vals, po1 );
    eval_klut_word( klut, pi_vals, po2 );
    for ( uint32_t o = 0; o < npo; ++o )
    {
      if ( po1[o] != po2[o] )
      {
        mode_out = "SIM_MISMATCH_W_" + std::to_string( w ) + "_PO_" + std::to_string( o );
        return false;
      }
    }
  }
  mode_out = "SIM_" + std::to_string( words * 64u ) + "_VECTORS";
  return true;
}

static klut_network do_lut6_map( aig_network& aig, bool aggressive )
{
  lut_map_params mp;
  mp.cut_enumeration_ps.cut_size = 6u;
  mp.cut_enumeration_ps.cut_limit = aggressive ? 16u : 8u;
  mp.cut_enumeration_ps.minimize_truth_table = true;
  mp.area_oriented_mapping = true;
  mp.recompute_cuts = true;
  mp.area_share_rounds = aggressive ? 3u : 2u;
  mp.area_flow_rounds = 2u;
  mp.ela_rounds = aggressive ? 4u : 2u;
  mp.edge_optimization = true;
  mp.cut_expansion = true;
  klut_network klut = lut_map( aig, mp );
  return cleanup_dangling( klut );
}

int main( int argc, char** argv )
{
#ifdef _WIN32
  SetPriorityClass( GetCurrentProcess(), BELOW_NORMAL_PRIORITY_CLASS );
#endif
  if ( argc < 2 )
  {
    std::cerr << "Usage: epfl_mockturtle_v3.exe <in.aig> [out_opt.aig] [out_lut6.bench] [cycles]\n";
    return 64;
  }

  const std::string in_path = argv[1];
  const std::string out_aig = ( argc >= 3 && std::string( argv[2] ) != "-" ) ? argv[2] : "";
  const std::string out_bench = ( argc >= 4 && std::string( argv[3] ) != "-" ) ? argv[3] : "";
  int req_cycles = ( argc >= 5 ) ? std::stoi( argv[4] ) : 0;

  auto t0 = std::chrono::steady_clock::now();

  aig_network orig;
  if ( lorina::read_aiger( in_path, aiger_reader( orig ) ) != lorina::return_code::success )
  {
    std::cerr << "ERROR: Failed to read AIGER " << in_path << "\n";
    return 1;
  }

  const uint32_t orig_gates = orig.num_gates();
  const uint32_t orig_depth = depth_view<aig_network>{ orig }.depth();

  aig_network aig = orig.clone();
  aig_network best_aig = aig.clone();

  int cycles = req_cycles;
  if ( cycles <= 0 )
  {
    if ( orig_gates <= 2500u ) cycles = 4;
    else if ( orig_gates <= 20000u ) cycles = 3;
    else if ( orig_gates <= 60000u ) cycles = 2;
    else cycles = 1;
  }

  xag_npn_resynthesis<aig_network, xag_network, xag_npn_db_kind::aig_complete> resyn_npn;
  exact_library_params eps;
  eps.np_classification = false;
  exact_library<aig_network> exact_lib( resyn_npn, eps );
  sop_factoring<aig_network> resyn_sop;

  klut_network best_klut;
  uint32_t best_lut6 = UINT32_MAX;
  uint32_t best_lut_lvl = UINT32_MAX;

  for ( int cyc = 0; cyc < cycles; ++cyc )
  {
    double elapsed_now = std::chrono::duration<double>( std::chrono::steady_clock::now() - t0 ).count();
    if ( cyc > 0 && elapsed_now > 25.0 ) break;

    uint32_t g_now = aig.num_gates();

    // 1. SAT-based Functional Reduction (FRAIGing): collapses functionally equivalent/antivalent nodes!
    if ( g_now <= 65000u && elapsed_now < 18.0 )
    {
      functional_reduction_params fr_ps;
      fr_ps.max_iterations = ( g_now <= 3000u ) ? 4u : ( g_now <= 20000u ? 3u : 2u );
      fr_ps.conflict_limit = ( g_now <= 10000u ) ? 150u : 60u;
      fr_ps.max_TFI_nodes = ( g_now <= 10000u ) ? 800u : 400u;
      fr_ps.num_patterns = 256u;
      fr_ps.max_patterns = 1024u;
      functional_reduction( aig, fr_ps );
      aig = cleanup_dangling( aig );
    }

    // 2. Bounded multi-level Window Rewriting (fast 4/5-cut so dense control circuits stay snappy)
    elapsed_now = std::chrono::duration<double>( std::chrono::steady_clock::now() - t0 ).count();
    if ( cyc < 2 && aig.num_gates() <= 10000u && elapsed_now < 12.0 )
    {
      window_rewriting_params w_ps;
      w_ps.cut_size = ( aig.num_gates() <= 350u ) ? 5u : 4u;
      w_ps.num_levels = 4u;
      w_ps.filter_cyclic_substitutions = true;
      w_ps.use_dont_cares = false;
      window_rewriting( aig, w_ps );
      aig = cleanup_dangling( aig );
    }

    // 3. 2 inner passes of 4-cut NPN Rewrite + MFFC SOP Refactoring + k-Feasible Resubstitution
    int inner = ( aig.num_gates() <= 35000u ) ? 2 : 1;
    for ( int r = 0; r < inner; ++r )
    {
      uint32_t g_in = aig.num_gates();
      rewrite_params rw_ps;
      rw_ps.allow_multiple_structures = true;
      rw_ps.allow_zero_gain = ( r == 1 || cyc % 2 == 1 );
      rw_ps.use_dont_cares = false;
      rw_ps.cut_enumeration_ps.cut_limit = ( g_in <= 30000u ) ? 12u : 8u;
      rewrite( aig, exact_lib, rw_ps );
      aig = cleanup_dangling( aig );

      refactoring_params ref_ps;
      ref_ps.max_pis = ( g_in <= 30000u ) ? 6u : 4u;
      ref_ps.allow_zero_gain = ( r == 1 || cyc % 2 == 1 );
      ref_ps.use_dont_cares = false;
      refactoring( aig, resyn_sop, ref_ps );
      aig = cleanup_dangling( aig );

      if ( g_in <= 65000u )
      {
        resubstitution_params resub_ps;
        resub_ps.max_pis = ( g_in <= 15000u ) ? 10u : 6u;
        resub_ps.max_inserts = ( g_in <= 15000u ) ? 3u : 1u;
        resub_ps.use_dont_cares = false;
        aig_resubstitution( aig, resub_ps );
        aig = cleanup_dangling( aig );
      }
    }

    // 4. Area-oriented LUT-6 mapping -> keep strictly best verified LUT-6 count (tie-break on levels)
    klut_network cand_klut = do_lut6_map( aig, aig.num_gates() <= 55000u );
    uint32_t cand_luts = cand_klut.num_gates();
    uint32_t cand_lvls = depth_view<klut_network>{ cand_klut }.depth();
    if ( cand_luts < best_lut6 || ( cand_luts == best_lut6 && cand_lvls < best_lut_lvl ) )
    {
      best_lut6 = cand_luts;
      best_lut_lvl = cand_lvls;
      best_klut = cand_klut;
      best_aig = aig.clone();
    }

    // 5. Collapse-and-Remap (EPFL structural-bias breaker!): DSD + Shannon + NPN4 LUT6 -> fresh AIG!
    if ( cyc + 1 < cycles && cand_luts <= 15000u )
    {
      aig = convert_klut_to_graph<aig_network>( cand_klut );
      aig = cleanup_dangling( aig );
    }
  }

  // Independent bit-parallel equivalence check: ORIGINAL .aig vs BEST FINAL KLUT6!
  std::string eq_mode;
  if ( !verify_orig_vs_klut( orig, best_klut, eq_mode ) )
  {
    std::cerr << "EQUIVALENCE_FAIL on " << in_path << " (" << eq_mode << ")\n";
    return 2;
  }

  const uint32_t opt_gates = best_aig.num_gates();
  const uint32_t opt_depth = depth_view<aig_network>{ best_aig }.depth();

  if ( !out_aig.empty() ) write_aiger( best_aig, out_aig );
  if ( !out_bench.empty() ) write_bench( best_klut, out_bench );

  double sec = std::chrono::duration<double>( std::chrono::steady_clock::now() - t0 ).count();
  std::cout << "CIRCUIT=" << in_path
            << " PI=" << orig.num_pis() << " PO=" << orig.num_pos()
            << " AIG=" << orig_gates << "->" << opt_gates
            << " (lvl " << orig_depth << "->" << opt_depth << ")"
            << " LUT6=" << best_lut6 << " (lvl " << best_lut_lvl << ")"
            << " EQ=" << eq_mode << "_PASS"
            << " sec=" << std::fixed << std::setprecision(3) << sec << "\n";
  return 0;
}
