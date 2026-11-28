// src/memory/memory_index.cpp — YOU IMPLEMENT. Spec §4.3.

#include "memory/memory_index.h"
//Given function setup:
//~memoryindex - frees every node in the tree
MemoryIndex::~MemoryIndex() {
    //call clear() (it deletes every node and resets root_ and count_)
}

//insert - adds a record, returns false and changes nothing if the id is already in the tree
bool MemoryIndex::insert(MemoryRecord rec) {
    //bool added = false
    //root_ = insert_node(root_, rec, &added)
    //if added is true, add one to count_
    //return added
}

//find - returns a pointer to the record with this id, or nullptr if it is not in the tree
const MemoryRecord* MemoryIndex::find(std::uint64_t id) const {
    //node = find_node(root_, id)
    //if node is nullptr, return nullptr
    //otherwise return a pointer to its record (&node->rec)
}

//remove - removes the record with this id, returns false if it is not in the tree
bool MemoryIndex::remove(std::uint64_t id) {
    //bool removed = false
    //root_ = remove_node(root_, id, &removed) (this also works when the root itself is removed)
    //if removed is true, subtract one from count_ (only here, never inside the helper)
    //return removed
}

std::size_t MemoryIndex::size() const noexcept { return count_; }

//height - number of nodes on the longest root-to-leaf path
std::size_t MemoryIndex::height() const {
    //return height_of(root_)
}

//for_each_in_order - calls fn on every record from the smallest id to the largest
void MemoryIndex::for_each_in_order(const std::function<void(const MemoryRecord&)>& fn) const {
    //call in_order(root_, fn)
}

//clear - removes every record
void MemoryIndex::clear() {
    //call destroy(root_) to delete every node
    //set root_ = nullptr and count_ = 0 (so the destructor does not free the nodes a second time)
}

//insert_node - puts rec into the subtree rooted at n, returns the new root of that subtree
MemoryIndex::Node* MemoryIndex::insert_node(Node* n, MemoryRecord& rec, bool* added) {
    //if n is nullptr, this is the empty spot for the record:
    // make a new Node, move rec into its rec field (std::move), set *added = true, return the new node
    //(the parent links the returned pointer in with n->left = ... or n->right = ..., that is how the new node gets attached)
    //if rec.id < n->rec.id, n->left = insert_node(n->left, rec, added)
    //else if rec.id > n->rec.id, n->right = insert_node(n->right, rec, added)
    //otherwise the id is already in the tree, so change nothing (*added stays false)
    //return n
}

//find_node - returns the node with this id in the subtree rooted at n, or nullptr
const MemoryIndex::Node* MemoryIndex::find_node(const Node* n, std::uint64_t id) {
    //if n is nullptr, return nullptr (the id is not in the tree)
    //if id == n->rec.id, return n
    //if id < n->rec.id, return find_node(n->left, id)
    //otherwise return find_node(n->right, id)
}

//remove_node - removes the node with this id from the subtree rooted at n, returns the new root of that subtree
MemoryIndex::Node* MemoryIndex::remove_node(Node* n, std::uint64_t id, bool* removed) {
    //if n is nullptr, return nullptr (the id is not in the tree, *removed stays false)
    //if id < n->rec.id: n->left = remove_node(n->left, id, removed), then return n
    //if id > n->rec.id: n->right = remove_node(n->right, id, removed), then return n
    //otherwise n is the node to remove, so set *removed = true
    //case 1 (leaf) and case 2 (one child):
    // if n->left is nullptr: save n->right, delete n, return the saved right child (nullptr if n was a leaf)
    // if n->right is nullptr: save n->left, delete n, return the saved left child
    //(a leaf has both children nullptr, so the first check catches it and returns nullptr, which unlinks it from its parent)
    //case 3 (two children):
    // successor = min_node(n->right) (the smallest id in the right subtree)
    // copy the successor's record into n (n->rec = successor->rec)
    //(n stays in place with its links, only its record changes, so the tree shape above n is untouched)
    // n->right = remove_node(n->right, successor's id, removed) to delete the old successor node
    // (the successor has no left child, so that call ends in case 1 or case 2, and its right child takes its place)
    // return n
}

//min_node - returns the node with the smallest id in the subtree rooted at n (n is not nullptr)
MemoryIndex::Node* MemoryIndex::min_node(Node* n) {
    //while n->left is not nullptr, move n to n->left
    //return n
}

//height_of - height of the subtree rooted at n
std::size_t MemoryIndex::height_of(const Node* n) {
    //if n is nullptr, return 0
    //otherwise return 1 + the larger of height_of(n->left) and height_of(n->right)
    //(this visits every node, so it is o(n), and on sequential ids the recursion goes n calls deep)
}

//in_order - calls fn on every record in the subtree rooted at n, smallest id first
void MemoryIndex::in_order(const Node* n, const std::function<void(const MemoryRecord&)>& fn) {
    //if n is nullptr, return
    //in_order(n->left, fn)
    //fn(n->rec)
    //in_order(n->right, fn)
}

//destroy - deletes every node in the subtree rooted at n
void MemoryIndex::destroy(Node* n) {
    //if n is nullptr, return
    //destroy(n->left)
    //destroy(n->right)
    //delete n (after both children, post-order, so no subtree is lost)
}
