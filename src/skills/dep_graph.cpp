// src/skills/dep_graph.cpp — YOU IMPLEMENT. Spec §6.2.

#include "skills/dep_graph.h"

#include <algorithm>
#include <unordered_set>

//add_node - adds a node with no requirements and returns false if it already exists
bool DepGraph::add_node(const std::string& name) {
    //if requires_.count(name) > 0, return false
    //otherwise requires_[name] = an empty vector, and return true
    //(having a key in requires_ is what makes a name a node, so has_node and node_count just check requires_)
}

//add_edge - records that from requires to, returns false if from is not a node or the edge already exists
bool DepGraph::add_edge(const std::string& from, const std::string& to) {
    //look up from with requires_.find(from)
    //if it is requires_.end(), return false (from is not a node)
    //walk through from's requirement list, if to is already in it, return false (the edge already exists)
    //otherwise push_back to ontro from's list and return true
    //(to does not have to be a node, order_from reports it as missing later)
}

//has_node - true if name is a node
bool DepGraph::has_node(const std::string& name) const {
    //return requires_.count(name) > 0
}

//node_count - number of nodes
std::size_t DepGraph::node_count() const noexcept {
    //return requires_.size()
}

//requirements - the direct requirements of name, or an empty list for an unknown name
const std::vector<std::string>& DepGraph::requirements(const std::string& name) const {
    //make a function-local static const empty vector (it lives for the whole program, so returning a reference to it is safe)
    //look up name with requires_.find(name) (requires_[name] does not compile in a const function)
    //if it is found, return the stored list
    //otherwise return the empty vector
}

//order_from - the load order for root (dependencies first, root last), or an error message
bool DepGraph::order_from(const std::string& root, std::vector<std::string>* out,
                          std::string* error) const {
    //if root is not a node, set *error = "unknown: " + root and return false
    //make an empty unordered_map<string, int> color (a name that is not in the map counts as white)
    //make an empty vector<string> path (the gray nodes on the current dfs path, in order)
    //clear *out
    //(color and path are local variables, made fresh for every order_from call, then passed into dfs)
    std::unordered_map<std::string, int> color; //placeholder
    std::vector<std::string> path; //placeholder
    return dfs(root, color, path, out, error);
}

//dfs - visits node's requirements depth first, then adds node to *out once it is finished
bool DepGraph::dfs(const std::string& node, std::unordered_map<std::string, int>& color,
                   std::vector<std::string>& path, std::vector<std::string>* out,
                   std::string* error) const {
    //color[node] = 1 (gray) and path.push_back(node)
    //for each requirement x of node, in the order the edges were added:
    // check 1: if x is not a node, set *error = "missing: " + x + " (required by " + node + ")" and return false
    // check 2: if x is gray, this is a cycle:
    //  find the position of x in path
    //  message = "cycle: " plus every name in path from x to the end, joined by " -> ", then " -> " and x
    //  set *error = message and return false
    //  (path only holds gray nodes, so a finished node like b in a>b, a>c, c>a never shows up in the message)
    // check 3: if x is white, call dfs(x, color, path, out, error), and if it returns false, return false (the error is already set)
    // check 4: if x is black, skip it (it is already finished, reaching it again is not a cycle)
    //color[node] = 2 (black) and path.pop_back()
    //(node is always the last name on path here, every deeper call already popped itself off)
    //out->push_back(node) (post-order: after everything it requires)
    //return true
    return true;
}

//dependents - every skill that needs name directly or indirectly, nearest first, then alphabetical
std::vector<std::string> DepGraph::dependents(const std::string& name) const {
    //step 1 (design choice, see dep_graph.h): rebuild the reversed edges from scratch
    // make an unordered_map<string, vector<string>> required_by
    // for each node and its requirement list in requires_:
    //  for each requirement r in the list, required_by[r].push_back(node) (node needs r, so node depends on r)
    //step 2: breadth first search one level at a time
    // make an unordered_set<string> seen, and insert name first (so a cycle cannot add name to the result)
    // (seen also stops a cycle from looping forever, each skill is added to result at most once)
    // (current_level holds every skill at distance d, next_level is built from it and holds distance d + 1)
    // current_level = a vector holding just name
    // make an empty result vector
    // while current_level is not empty:
    //  make an empty next_level vector
    //  for each skill in current_level:
    //    look up the skill in required_by with find (it may have no dependents at all)
    //    for each dependent d, if d is not in seen, insert d into seen and push_back d onto next_level
    //  std::sort(next_level) so names at the same distance are alphabetical
    //  push_back every name in next_level onto result (closer levels are always added first)
    //  current_level = next_level
    std::vector<std::string> result; //placeholder
    return result;
}
