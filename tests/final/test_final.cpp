// tests/final/test_final.cpp — YOUR TEST SUITE (spec §8).
//
// You need at least 20 tests. The 8 examples below are given and count:
//   Memory  (4): heap, lru, bst, ctx
//   Policy  (2): pol x2
//   Skills  (2): graph, index
// Write at least 12 more of your own, covering the list in spec §8.
// Name tests <area>_<what> with the areas heap, lru, bst, ctx, pol, graph,
// index, so the summary groups them.
//
//   ./build/test_final              run everything
//   ./build/test_final lru_         only tests whose names start with lru_
//   ./build/test_final =lru_evicts_least_recently_used    one test, exactly
//   ./build/test_final --list       list test names
//
// If a sanitizer error (ASan/UBSan) aborts the run, the tests after it do
// not run: rerun the failing test alone with =its_name and read the FIRST
// stack frame that is in your own file.
//
// CHECK_EQ(a, b) prints both values when it fails (vectors too), so prefer
// it over CHECK(a == b).
//
// Helpers you can use (tests/test_helpers.h): TempDir, write_text,
// write_skill, FixedPolicy, ScriptedConfirmer, LinesInput, StringOutput,
// parse_ok, args1. ManualClock is in policy/policy.h.

#include "../mini_test.h"
#include "../test_helpers.h"

#include "memory/context_builder.h"
#include "memory/memory_index.h"
#include "memory/memory_store.h"
#include "policy/policies.h"
#include "policy/policy_chain.h"
#include "skills/dep_graph.h"
#include "skills/skill_catalog.h"
#include "skills/skill_index.h"
#include "util/lru_cache.h"
#include "util/min_heap.h"

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <memory>
#include <numeric>
#include <random>
#include <string>
#include <utility>
#include <vector>

// =========================================================================
// Memory — 4 examples
// =========================================================================

// Example 1 (heap): items come back smallest first, duplicates included.
TEST(heap_pops_in_order) {
    MinHeap<int> h;
    for (int x : {5, 1, 4, 1, 3}) h.push(x);
    CHECK_EQ(h.size(), std::size_t{5});
    CHECK_EQ(h.top(), 1);
    std::vector<int> got;
    while (!h.empty()) got.push_back(h.pop());
    CHECK_EQ(got, (std::vector<int>{1, 1, 3, 4, 5}));
}

// Example 2 (lru): the least recently USED entry is evicted, and get()
// counts as a use.
TEST(lru_evicts_least_recently_used) {
    LruCache<std::string, int> c(2);
    c.put("a", 1);
    c.put("b", 2);
    REQUIRE(c.get("a") != nullptr);   // "a" is now the most recent
    c.put("c", 3);                    // full: "b" must go
    CHECK(c.contains("a"));
    CHECK(!c.contains("b"));
    CHECK_EQ(c.keys_mru_to_lru(), (std::vector<std::string>{"c", "a"}));
    CHECK_EQ(c.stats().evictions, std::size_t{1});
}

// Example 3 (bst): removing a node with two children keeps the tree sorted,
// keeps every other record, and lowers size() by exactly one.
TEST(bst_remove_two_children) {
    MemoryIndex t;
    for (std::uint64_t id : {50, 30, 70, 60, 80}) REQUIRE(t.insert(MemoryRecord{id, "m" + std::to_string(id)}));
    REQUIRE(t.remove(70));
    std::vector<std::uint64_t> ids;
    t.for_each_in_order([&](const MemoryRecord& r) { ids.push_back(r.id); });
    CHECK_EQ(ids, (std::vector<std::uint64_t>{30, 50, 60, 80}));
    CHECK(t.find(70) == nullptr);
    REQUIRE(t.find(80) != nullptr);
    CHECK_EQ(t.find(80)->text, std::string("m80"));
    CHECK_EQ(t.size(), std::size_t{4});
}

// Example 4 (ctx): the worked example in spec §4.4.
TEST(ctx_spec_example) {
    std::vector<ContextItem> items{
        {Role::System, 10, false},     // 0  protected
        {Role::User, 10, false},       // 1
        {Role::Assistant, 10, false},  // 2  dropped 3rd (oldest assistant)
        {Role::Tool, 10, false},       // 3  dropped 1st
        {Role::Assistant, 10, false},  // 4
        {Role::Tool, 10, false},       // 5  dropped 2nd
        {Role::User, 10, false},       // 6  recent: protected
        {Role::Assistant, 10, false}}; // 7  recent: protected
    ContextPlan p = select_context(items, 50, 2);
    CHECK_EQ(p.keep, (std::vector<std::size_t>{0, 1, 4, 6, 7}));
    CHECK_EQ(p.total_tokens, std::size_t{50});
    CHECK(!p.over_budget);
}

// =========================================================================
// Policy — 2 examples
// =========================================================================

// Example 5 (pol): the sliding window. A request exactly `window` seconds
// after an allowed one no longer counts it.
TEST(pol_rate_limit_window_boundary) {
    ManualClock clock(100);
    RateLimitPolicy p(2, 10.0, clock);   // at most 2 per 10 s
    CommandRequest req;
    req.program = "ls";
    CHECK(p.evaluate(req).kind == Decision::Kind::Allow);   // t = 100
    clock.advance(1);
    CHECK(p.evaluate(req).kind == Decision::Kind::Allow);   // t = 101
    clock.advance(1);
    CHECK(p.evaluate(req).kind == Decision::Kind::Deny);    // t = 102: two in the window
    clock.advance(8);
    CHECK(p.evaluate(req).kind == Decision::Kind::Allow);   // t = 110: 100 has left (110 - 100 = 10)
    CHECK(p.tracked() <= 2u);
}

// Example 6 (pol): first Deny wins and later policies are not asked; with no
// Deny, the FIRST Ask is returned unchanged.
TEST(pol_chain_first_deny_stops_first_ask_wins) {
    auto ask1 = std::make_unique<FixedPolicy>(Decision::Kind::Ask, "ask1");
    auto ask2 = std::make_unique<FixedPolicy>(Decision::Kind::Ask, "ask2");
    PolicyChain chain;
    REQUIRE(chain.add(std::make_unique<FixedPolicy>(Decision::Kind::Allow, "ok")));
    REQUIRE(chain.add(std::move(ask1)));
    REQUIRE(chain.add(std::move(ask2)));
    CommandRequest req;
    req.program = "git";
    Decision d = chain.evaluate(req);
    CHECK(d.kind == Decision::Kind::Ask);
    CHECK_EQ(d.policy, std::string("ask1"));

    auto deny = std::make_unique<FixedPolicy>(Decision::Kind::Deny, "no");
    auto after = std::make_unique<FixedPolicy>(Decision::Kind::Allow, "after");
    FixedPolicy* after_ptr = after.get();   // still valid: the chain owns it now
    REQUIRE(chain.add(std::move(deny)));
    REQUIRE(chain.add(std::move(after)));
    d = chain.evaluate(req);
    CHECK(d.kind == Decision::Kind::Deny);
    CHECK_EQ(d.policy, std::string("no"));
    CHECK_EQ(after_ptr->calls, 0);     // never evaluated: the chain stopped at the Deny
}

// =========================================================================
// Skills — 2 examples
// =========================================================================

// Example 7 (graph): post-order load order, and a cycle message that lists
// only the nodes still on the DFS path (b is already finished).
TEST(graph_order_and_cycle_message) {
    DepGraph g;
    for (const char* n : {"a", "b", "c", "d"}) g.add_node(n);
    g.add_edge("a", "b");   // a requires b
    g.add_edge("a", "c");
    g.add_edge("b", "d");
    g.add_edge("c", "d");   // diamond: d is reached twice, but it is not a cycle
    std::vector<std::string> order;
    std::string error;
    REQUIRE(g.order_from("a", &order, &error));
    CHECK_EQ(order, (std::vector<std::string>{"d", "b", "c", "a"}));

    g.add_edge("c", "a");   // now a -> c -> a is a cycle
    CHECK(!g.order_from("a", &order, &error));
    CHECK_EQ(error, std::string("cycle: a -> c -> a"));
}

// Example 8 (index): rank by number of distinct query words; ties go to the
// smaller doc id.
TEST(index_ranking_and_ties) {
    SkillIndex ix;
    ix.add(0, "format numbers");
    ix.add(1, "csv report with table and numbers");
    ix.add(2, "table format");
    ix.add(3, "unrelated");
    CHECK_EQ(ix.search("csv table numbers", 10), (std::vector<std::size_t>{1, 0, 2}));
    CHECK_EQ(ix.search("format table", 1), (std::vector<std::size_t>{2}));
    REQUIRE(ix.postings("numbers") != nullptr);
    CHECK_EQ(*ix.postings("numbers"), (std::vector<std::size_t>{0, 1}));
}

// =========================================================================
// Your tests (at least 12 more). Spec §8 lists what they must cover.
// =========================================================================

//timing tests need #include <algorithm>, <chrono>, <iostream> and <random> added at the top
//(std::sort is fine in tests but forbidden inside the data structure files)

//heap_empty_throws_and_top_k_edges - spec §8 item 1: empty heap and top_k edge cases
TEST(heap_empty_throws_and_top_k_edges) {
    //make an empty MinHeap<int>
    MinHeap<int> h;
    // and check that top() and pop() throw std::out_of_range
    CHECK_THROWS(h.top(), std::out_of_range);
    CHECK_THROWS(h.pop(), std::out_of_range);

    //top_k({5, 1, 9, 3, 7}, 0) should be empty
    //top_k({5, 1, 9, 3, 7}, 10) (k bigger than n) should be {9, 7, 5, 3, 1}
    //top_k({5, 1, 9, 3, 7}, 2) should be {9, 7} (the spec example)
    std::vector<int> data = {5, 1, 9, 3, 7};
    CHECK_EQ(top_k(data, 0), (std::vector<int>{}));
    CHECK_EQ(top_k(data, 10), (std::vector<int>{9, 7, 5, 3, 1}));
    CHECK_EQ(top_k(data, 2), (std::vector<int>{9, 7}));
}

//heap_top_k_matches_sort_and_timing - spec §8 item 1: agrees with a full sort, and print both times
TEST(heap_top_k_matches_sort_and_timing) {

    std::mt19937 rng(621); // fixed seed for repeatability
    std::vector<int> data(100000); // allocate space for 100,000 random ints
	for (std::size_t i = 0; i < data.size(); ++i) { //for each element, assign a random int
		data[i] = rng();
	}
    //time top_k(data, 10) with std::chrono::steady_clock
    auto start = std::chrono::steady_clock::now(); //start timing top_k
    auto topk_result = top_k(data, 10);// call top_k with k=10
    auto end = std::chrono::steady_clock::now(); //end timing top_k
    double topk_time = std::chrono::duration<double, std::milli>(end - start).count();

    //time std::sort on a copy of the data
    auto data_copy = data; // make a copy of the data to sort
    start = std::chrono::steady_clock::now(); //start timing sort
    std::sort(data_copy.begin(), data_copy.end(), std::greater<int>());
    std::vector<int> sorted_top10(data_copy.begin(), data_copy.begin() + 10);
    end = std::chrono::steady_clock::now(); //end timing sort
    double sort_time = std::chrono::duration<double, std::milli>(end - start).count();

    //check that the top_k result matches the sorted top 10
    CHECK_EQ(topk_result, sorted_top10);
    //print both times in milliseconds with std::cout (these numbers go in the design log)
    std::cout << "top_k time: " << topk_time << " ms\n";
    std::cout << "sort time: " << sort_time << " ms\n";
}

//lru_get_refreshes_and_put_updates - spec §8 item 2: recency, update in place, and stats
TEST(lru_get_refreshes_and_put_updates) {
    LruCache<std::string, std::string> cache(3); //make a cache of capacity 3
    cache.put("a", "value_a");
    cache.put("b", "value_b");
    cache.put("c", "value_c");

    const std::string* value_a = cache.get("a"); //get "a" to make it most recent
    CHECK_EQ(value_a != nullptr, true); //check that "a" was found
    CHECK_EQ(cache.keys_mru_to_lru(), (std::vector<std::string>{"a", "c", "b"})); //check MRU order after access

    cache.put("b", "21"); //update the value of "b" to 21
    CHECK_EQ(cache.stats().evictions, std::size_t{0});
	CHECK_EQ(cache.keys_mru_to_lru(), (std::vector<std::string>{"b", "a", "c"}));
	const std::string* hit_b = cache.get("b"); //verify the updated value was stored
	REQUIRE(hit_b != nullptr);
	CHECK_EQ(*hit_b, std::string("21"));
    CHECK_EQ(cache.stats().evictions, std::size_t{0}); //no evictions should have occurred
    const std::string* value_zzz = cache.get("zzz"); //get a missing key
    CHECK_EQ(value_zzz == nullptr, true); //should return nullptr
    auto stats = cache.stats();
    CHECK_EQ(stats.hits, std::size_t{2}); // "a" and "b" were hits
    CHECK_EQ(stats.misses, std::size_t{1}); // "zzz" was a miss
    CHECK_EQ(stats.evictions, std::size_t{0}); //no evictions occurred
}

//lru_capacity_zero_and_one - spec §8 item 2: the two smallest capacities
TEST(lru_capacity_zero_and_one) {
    //capacity 0: put a key, check size() is 0, contains is false, get returns nullptr
    LruCache<std::string, std::string> cache_zero(0); //capacity 0 cache
    cache_zero.put("a", "value_a_test0"); //attempt to put a key in a capacity 0 cache
    CHECK_EQ(cache_zero.size(), std::size_t{0}); //size should remain 0 for capacity 0 cache
    CHECK_EQ(cache_zero.contains("a"), false); //key "a" should not be contained
    CHECK(cache_zero.get("a") == nullptr); //getting "a" should return nullptr
    //capacity 1: put "a" then "b", check only "b" is left and evictions is 1
    LruCache<std::string, std::string> cache_one(1); //capacity 1 cache
    cache_one.put("a", "value_a_test1"); //put "a" in the cache
    cache_one.put("b", "value_b_test1"); //put "b" which should evict "a"
    CHECK_EQ(cache_one.size(), std::size_t{1}); //size should be 1
    CHECK_EQ(cache_one.contains("a"), false); //"a" should have been evicted
    CHECK_EQ(cache_one.contains("b"), true); //"b"should be present
    CHECK_EQ(cache_one.keys_mru_to_lru(), (std::vector<std::string>{"b"}));
	CHECK_EQ(cache_one.stats().evictions, std::size_t{1});
}

//lru_erase_head_middle_tail - spec §8 item 2: erase from every position in the list
TEST(lru_erase_head_middle_tail) {
    //make a cache of capacity 5 and put "a" through "e" (list is e d c b a)
    //erase the middle ("c"), check keys_mru_to_lru() is {"e", "d", "b", "a"}
    //erase the head ("e"), check keys_mru_to_lru() is {"d", "b", "a"}
    //erase the tail ("a"), check keys_mru_to_lru() is {"d", "b"}
    //erase a missing key should return false, and evictions should still be 0
    LruCache<std::string, std::string> cache(5); //capacity 5 cache
    cache.put("a", "value_a");
    cache.put("b", "value_b");
    cache.put("c", "value_c");
    cache.put("d", "value_d");
    cache.put("e", "value_e");
    CHECK_EQ(cache.keys_mru_to_lru(), (std::vector<std::string>{"e", "d", "c", "b", "a"}));
    CHECK_EQ(cache.erase("c"), true); //erase middle
    CHECK_EQ(cache.keys_mru_to_lru(), (std::vector<std::string>{"e", "d", "b", "a"}));
    CHECK_EQ(cache.erase("e"), true); //erase head
    CHECK_EQ(cache.keys_mru_to_lru(), (std::vector<std::string>{"d", "b", "a"}));
    CHECK_EQ(cache.erase("a"), true); //erase tail
    CHECK_EQ(cache.keys_mru_to_lru(), (std::vector<std::string>{"d", "b"}));
    CHECK_EQ(cache.erase("z"), false); //erase missing key
    CHECK_EQ(cache.stats().evictions, std::size_t{0}); //no evictions should have occurred
}

//bst_remove_leaf_one_child_root - spec §8 item 3: the other removal cases, the root, and duplicates
TEST(bst_remove_leaf_one_child_root) {
    MemoryIndex bst;
    std::vector<std::uint64_t> values{50, 30, 70, 20, 40, 60, 80};
    for (std::uint64_t v : values) {
        //insert 50, 30, 70, 20, 40, 60, 80
        REQUIRE(bst.insert(MemoryRecord{v, "m" + std::to_string(v)}));
    }
    CHECK_EQ(bst.size(), std::size_t{7});
    CHECK_EQ(bst.insert(MemoryRecord{50, "duplicate"}), false); //duplicate insert should return false
    CHECK_EQ(bst.size(), std::size_t{7}); //size should remain 7

    CHECK_EQ(bst.remove(20), true); //remove leaf
    CHECK_EQ(bst.size(), std::size_t{6});
    CHECK_EQ(bst.remove(30), true); //remove node with one child
    CHECK_EQ(bst.size(), std::size_t{5});
    CHECK_EQ(bst.remove(50), true); //remove root with two children
    CHECK_EQ(bst.size(), std::size_t{4});

    std::vector<std::uint64_t> in_order;
    bst.for_each_in_order([&](const MemoryRecord& r) { in_order.push_back(r.id); });
    CHECK_EQ(in_order, (std::vector<std::uint64_t>{40, 60, 70, 80}));
    CHECK(bst.find(50) == nullptr); //root should be gone
    CHECK_EQ(bst.remove(999), false); //remove missing id should return false
}

//bst_in_order_and_hand_drawn_height - spec §8 item 3: sorted in-order, a known height, and print two heights
TEST(bst_in_order_and_hand_drawn_height) {
    //insert ids in a mixed order, check for_each_in_order gives them sorted
    //draw a small tree by hand (for example 50, 30, 70, 20 has height 3) and CHECK_EQ its height()
    //insert ids 1 to 1000 in order into a new tree, print height() (should be 1000)
    //insert ids 1 to 1000 shuffled (std::shuffle with a fixed seed) into another tree, print height() (much smaller)
    MemoryIndex small; //create a small tree for testing in-order and height
    for (std::uint64_t v : {50, 30, 70, 20}) {
        REQUIRE(small.insert(MemoryRecord{v, "m" + std::to_string(v)}));
    }
    std::vector<std::uint64_t> ids;
    small.for_each_in_order([&](const MemoryRecord& r) { ids.push_back(r.id); });
    CHECK_EQ(ids, (std::vector<std::uint64_t>{20, 30, 50, 70}));
    CHECK_EQ(small.height(), std::size_t{3});

    MemoryIndex sequential; //create a sequential tree for testing height
    for (std::uint64_t v = 1; v <= 1000; ++v) {
        REQUIRE(sequential.insert(MemoryRecord{v, "m" + std::to_string(v)}));
    }
    std::cout << "Sequential height: " << sequential.height() << "\n"; //print height of sequential tree
    CHECK_EQ(sequential.size(), std::size_t{1000}); //sequential tree should have 1000 nodes

    MemoryIndex shuffled; //create a shuffled tree for testing height
    std::vector<std::uint64_t> values(1000);
    std::iota(values.begin(), values.end(), 1); //fill values with 1 to 1000
    std::shuffle(values.begin(), values.end(), std::mt19937{631}); //use fixed seed for reproducibility - ensures the shuffled tree is consistent across runs
	for (std::size_t i = 0; i < values.size(); ++i) { //insert shuffled values into the tree
		REQUIRE(shuffled.insert(MemoryRecord{values[i], "m"}));
	}
	CHECK(shuffled.height() < sequential.height()); //shuffled tree is much shorter
	std::cout << "bst height (n=1000): sequential=" << sequential.height() << ", shuffled=" << shuffled.height() << "\n";
}

//ctx_protected_items_and_over_budget - spec §8 item 4: system, pinned and recent items always survive
TEST(ctx_protected_items_and_over_budget) {
    //build items with one System, one pinned User, some Tool and Assistant items, and keep_recent = 2
    //use a budget so small that every unprotected item must go
    //check plan.keep holds only the system, pinned and last 2 indices
    //check over_budget is true when even those are over the budget
    //check a budget bigger than the total keeps every index and over_budget is false
    std::vector<ContextItem> items{ //vector to hold context items for testing protected items and over budge
        {Role::System, 20, false},    //0 protected (system)
		{Role::User, 15, true},       //1 protected (pinned)
		{Role::Tool, 10, false},      //2 unprotected
		{Role::Assistant, 10, false}, //3 unprotected
		{Role::User, 15, false},      //4 protected (recent)
		{Role::Assistant, 15, false}  //5 protected (recent)
    };
    //vector now holds context items for testing protected items and over budget scenarios

    ContextPlan tight = select_context(items, 30, 2); //budget too small even for protected items (total protected = 65)
	CHECK_EQ(tight.keep, (std::vector<std::size_t>{0, 1, 4, 5})); //all protected items survive
	CHECK_EQ(tight.total_tokens, std::size_t{65});
	CHECK(tight.over_budget); //still over budget after dropping every unprotected item
	ContextPlan roomy = select_context(items, 100, 2); //budget fits all 85 tokens
	CHECK_EQ(roomy.keep, (std::vector<std::size_t>{0, 1, 2, 3, 4, 5}));
	CHECK_EQ(roomy.total_tokens, std::size_t{85});
	CHECK(!roomy.over_budget);
}


//pol_each_policy_cases - spec §8 item 5: allow, deny and ask for each single policy
TEST(pol_each_policy_cases) {
    //AllowlistPolicy({"ls"}): "ls" is Allow, "rm" is Deny, and policy is "allowlist"
    //ArgumentPatternPolicy({";", "rm -rf"}): {"cat", {"a;", "b"}} is Deny, {"rm", {"-rf", "/"}} is Deny, {"ls"} is Allow
    //ConfirmPolicy({"git"}): "git" is Ask, "ls" is Allow
    //RateLimitPolicy(0, 10.0, clock): any request is Deny
    //(make a ManualClock clock first, and a CommandRequest with req.program and req.args set for each case)
    //check every decision has a non-empty reason
}

//pol_nested_chain_and_empty_chain - spec §8 item 5: deny by default and nested chains
TEST(pol_nested_chain_and_empty_chain) {
    //an empty PolicyChain should Deny with policy "chain"
    //add(nullptr) should return false and size() should stay 0
    //make an inner chain holding FixedPolicy(Deny, "inner_deny"), add it to an outer chain after a FixedPolicy(Allow)
    //the outer chain should Deny and the policy should be "inner_deny" (the leaf, not "chain")
    //a chain of only Allow policies should Allow with policy "chain"
}

//graph_chain_cycles_and_missing - spec §8 item 6: chain, diamond, self-loop, three-node cycle, missing requirement
TEST(graph_chain_cycles_and_missing) {
    //chain a>b, b>c: order_from("a") is {"c", "b", "a"}
    //diamond a>b, a>c, b>d, c>d: order is {"d", "b", "c", "a"} and every skill appears once
    //self-loop a>a: error is "cycle: a -> a"
    //three-node cycle a>b, b>c, c>a: error is "cycle: a -> b -> c -> a"
    //missing a>b, b>gone: error is "missing: gone (required by b)"
    //unknown root: order_from("nope") error is "unknown: nope"
}

//graph_dependents_order - spec §8 item 6: nearest first, alphabetical within a level
TEST(graph_dependents_order) {
    //build x requires base, a requires base, top requires a, top requires x
    //dependents("base") should be {"a", "x", "top"} (distance 1 sorted, then distance 2)
    //dependents of a name that is not a node but is required (a missing skill) should still work
    //add a cycle and check dependents still ends and does not include the name itself
}

//index_postings_once_and_timing - spec §8 item 7: postings once per document, empty cases, and print timings
TEST(index_postings_once_and_timing) {
    //add(0, "table table format"): postings("table") should be {0} (only once)
    //search("", 5) and search("nothing here", 5) and search("table", 0) should all be empty
    //for 100, 1000 and 5000 generated documents (made of random words from a small word list):
    // build a SkillIndex and a vector<string> of the same documents
    // time many search() calls and many linear_search() calls with std::chrono::steady_clock
    // CHECK_EQ that both give the same result
    // print the average time per query for each (this is the design log table)
    // (average = total time / number of queries, use the same queries for both so the comparison is fair)
}



int main(int argc, char** argv) { return mt::run_all(argc, argv); }

