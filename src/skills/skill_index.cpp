// src/skills/skill_index.cpp — YOU IMPLEMENT. Spec §6.3.

#include "skills/skill_index.h"
#include "util/min_heap.h"
#include "util/text.h"

#include <utility>

namespace {
//worse_score - functor passed to top_k, returns true when pair a is worse than pair b
//each pair is (score, doc_id): a lower score is worse, and with equal scores the larger doc_id is worse
struct WorseScore {
    bool operator()(const std::pair<std::size_t, std::size_t>& a,
                    const std::pair<std::size_t, std::size_t>& b) const {
        if (a.first < b.first) { //a has a lower score, so it is worse
            return true;
        }
        if (a.first == b.first) { //scores are equal, compare doc_id (larger doc_id is worse)
            return (a.second > b.second);
        }
        if (a.first > b.first) { //a has a higher score, so it is not worse
            return false;
        }//otherwise, return false
        return false;
    }
};
}

//add - adds doc_id to the posting list of every distinct word in text
void SkillIndex::add(std::size_t doc_id, std::string_view text) {
    for (const auto& word : util::unique_tokens(text)) { //for each word in unique_tokens(text) (unique, so a repeated word only posts doc_id once)
        postings_[std::string(word)].push_back(doc_id); //create or append to the posting list for this word
}
}

//postings - the posting list for a word, or nullptr if no document has it
const std::vector<std::size_t>* SkillIndex::postings(std::string_view word) const {
    //look the word up with postings_.find(std::string(word)) (find with a string_view does not compile in c++17)
    //if it is postings_.end(), return nullptr
    //otherwise return the address of the list inside the map (&it->second)
}

//word_count - number of distinct words in the index
std::size_t SkillIndex::word_count() const noexcept {
    //return postings_.size()
}

//search - up to k doc ids that share the most distinct words with the query, best first
std::vector<std::size_t> SkillIndex::search(std::string_view query, std::size_t k) const {
    //if k is 0, return an empty vector
    //make an unordered_map<size_t, size_t> score (doc_id -> how many distinct query words it contains)
    //for each word in unique_tokens(query) (a repeated query word only counts once):
    // list = postings(word)
    // if list is nullptr, skip this word
    // otherwise for each doc_id in the list, add one to score[doc_id]
    // (score[doc_id] is fine here, a doc seen for the first time starts at 0 and only matching docs ever get an entry)
    //if score is empty (empty query or no matches), return an empty vector
    //copy every (score, doc_id) pair out of the map into a vector<std::pair<size_t, size_t>> pairs
    //best = top_k(pairs, k, WorseScore()) (best first, no sorting)
    //make a result vector and push_back the doc_id (.second) of each pair in best
    std::vector<std::size_t> result; //placeholder
    return result;
}
