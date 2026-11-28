// include/util/lru_cache.h
//
// YOU IMPLEMENT (this whole file; it is a template). Spec §4.2.
//
// A fixed-capacity cache that evicts the Least Recently Used entry.
// Both get() and put() must be O(1) (expected), so it is built from two
// structures that point at the same nodes:
//
//   std::unordered_map<Key, Node*>   finds a key's node in O(1)
//   a doubly linked list of Nodes    keeps recency order:
//        head_ = most recently used ... tail_ = least recently used
//
// Rules for this file:
//   * Write the doubly linked list yourself (Node with prev/next pointers,
//     new/delete inside this class only). Do NOT use std::list, std::deque
//     or std::forward_list (don't even #include their headers), or a
//     std::vector you shift around (spec §7.3).
//   * std::unordered_map is allowed (and expected) for the key -> Node* index.
//   * No leaks, no double frees: ASan runs on every test.

#pragma once
#include <cstddef>
#include <functional>
#include <unordered_map>
#include <utility>
#include <vector>

template <typename Key, typename Value, typename Hash = std::hash<Key>>
class LruCache {
public:
    struct Stats {
        std::size_t hits = 0;        // get() found the key
        std::size_t misses = 0;      // get() did not find the key
        std::size_t evictions = 0;   // put() removed the LRU entry to make room
    };

    // A cache holding at most `capacity` entries. Capacity 0 is legal: such a
    // cache never stores anything (every get() is a miss).
    explicit LruCache(std::size_t capacity) : capacity_(capacity) {}

    // Frees every node.
    ~LruCache() { clear(); }

    // Copying a cache of raw-pointer nodes is not needed; forbid it.
    LruCache(const LruCache&) = delete;
    LruCache& operator=(const LruCache&) = delete;
    //Using the simplistic naming convention for the functions: get, put, contains, erase, clear given in spec
    //get function - looks up a key, on a hit moves it to the front and returns its value, on a miss returns nullptr
    const Value* get(const Key& key) {
        //look the key up with map_.find(key) (never map_[key], on a miss that inserts the key)
        //if it is map_.end(): add one to stats_.misses and return nullptr
        //otherwise get the node pointer from the map entry
        //move the node to the front: unlink(node) then push_front(node)
        //(head_ is the most recently used node and tail_ is the least recently used one)
        //add one to stats_.hits
        //return a pointer to the node's value (&node->value)
    }

    //put - adds or updates a key, evicting the least recently used entry if the cache is full
    void put(const Key& key, Value value) {
        //if capacity_ is 0, do nothing and return
        //look the key up with map_.find(key)
        //if the key is already there:
        // replace node->value with the new value (std::move it in)
        // move the node to the front: unlink(node) then push_front(node)
        // return (no eviction, no hit or miss counted)
        //if the key was not found (the return above only happens for an existing key), the steps below run:
        // if the cache is full (map_.size() == capacity_):
        //  victim = tail_ (the least recently used node)
        //  unlink(victim)
        //  map_.erase(victim->key) (do this before deleting the node)
        //  delete victim
        //  add one to stats_.evictions
        // make the new node with new Node{key, std::move(value), nullptr, nullptr}
        // push_front(the new node)
        // store the new node pointer in map_ under key
    }

    //contains - true if the key is cached, does not change recency or stats
    bool contains(const Key& key) const {
        //return true if map_.find(key) is not map_.end() (map_[key] does not compile in a const function)
    }

    //erase - removes the key if it is cached (not an eviction), returns whether it was there
    bool erase(const Key& key) {
        //look the key up with map_.find(key)
        //if it is map_.end(), return false
        //otherwise get the node pointer, unlink(node), erase the key from map_, then delete the node
        //(unlink first so the neighbors stop pointing at the node before it is freed)
        //return true
    }

    //clear - deletes every node and empties the map, stats are kept
    void clear() {
        // current = head_
        // while current is not nullptr:
        //  save current->next in a local variable (it cannot be read after delete)
        //  delete current
        //  current = the saved next node
        // map_.clear()
        // set head_ and tail_ to nullptr
    }

    std::size_t size() const noexcept { return map_.size(); }
    std::size_t capacity() const noexcept { return capacity_; }
    Stats       stats() const noexcept { return stats_; }

    // Keys from most to least recently used, by walking the list from head_.
    // Used by the tests to check your recency order.
    std::vector<Key> keys_mru_to_lru() const {
        std::vector<Key> out;
        for (Node* n = head_; n != nullptr; n = n->next) out.push_back(n->key);
        return out;
    }

private:
    struct Node {
        Key   key;
        Value value;
        Node* prev;
        Node* next;
    };

    //unlink - takes node n out of the list without deleting it
    void unlink(Node* n) {
        //if n->prev is not nullptr, set n->prev->next = n->next
        //otherwise n was the head, so head_ = n->next
        //if n->next is not nullptr, set n->next->prev = n->prev
        //otherwise n was the tail, so tail_ = n->prev
        //set n->prev and n->next to nullptr
        //(unlinking the only node leaves head_ and tail_ both nullptr)
        //(at most 4 pointer writes no matter how long the list is, so unlink is o(1))
    }

    //push_front- puts node n at the front of the list as the most recently used
    void push_front(Node* n) {
        //set n->prev = nullptr and n->next = head_
        //if head_ is not nullptr, set head_->prev = n
        //otherwise the list was empty, so tail_ = n too
        //head_ = n
    }

    //map_ and the list share the same Node pointers: map_ finds a node by key in o(1), the list keeps the recency order
    std::unordered_map<Key, Node*, Hash> map_;
    Node*       head_ = nullptr;
    Node*       tail_ = nullptr;
    std::size_t capacity_;
    Stats       stats_;
};
