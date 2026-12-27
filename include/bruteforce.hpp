#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>
#include "metrics.hpp"
#include "store.hpp"
#include <queue>

namespace vf {
    inline std::vector<std::int64_t> bruteforce_sorted(const VectorStore& store,const float* query,std::size_t k,Metric metric) {

        std::vector<std::pair<float, std::int64_t>> all;

        for (std::size_t r = 0; r < store.size(); r++) {
            float cost;
            if (metric == Metric::Euclidean) {
                cost = cost_euclid(query, store.row(r), store.dim());
            } else if (metric == Metric::Dot) {
                cost = cost_dot(query, store.row(r), store.dim());
            } else {
                cost = cost_cosine(query, store.row(r), store.dim());
            }
            all.push_back({cost , store.id_at(r)});
        
        }

        std::sort(all.begin(), all.end());

        std::vector<std::int64_t> ans;

        for (std::size_t i = 0; i < std::min(all.size() , k); i++){
            ans.push_back(all[i].second);
        }

        return ans;
        
    }

    inline std::vector<std::int64_t> bruteforce(const VectorStore& store,const float* query,std::size_t k,Metric metric) {

        if (k == 0 || store.size() == 0 || query == nullptr) return {};
        
        std::priority_queue<std::pair<float, std::int64_t>> heap;

        for (std::size_t r = 0; r < store.size(); r++) {
            float cost;
            if (metric == Metric::Euclidean) {
                cost = cost_euclid(query, store.row(r), store.dim());
            } else if (metric == Metric::Dot) {
                cost = cost_dot(query, store.row(r), store.dim());
            } else {
                cost = cost_cosine(query, store.row(r), store.dim());
            }
            std::pair<float, std::int64_t> cand(cost, store.id_at(r));
            
            if(heap.size() < k){
                heap.push(cand);
            }
            else{
                if(heap.top() > cand){heap.pop();heap.push(cand);}
            }
        }

        std::vector<std::int64_t> ans;
        while(heap.size() != 0){
            ans.push_back(heap.top().second);
            heap.pop();
        }
        std::reverse(ans.begin(), ans.end());
        return ans;
    }


}