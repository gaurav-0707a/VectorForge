#pragma once
#include <cstddef>
#include <cstdint>
#include <unordered_map>
#include <vector>

namespace vf {
    class VectorStore{
        public:
            explicit VectorStore(std::size_t dim) : dim_(dim) {}
            bool add(std::int64_t id, const float* vec, std::size_t len) {
                if(id2row.count(id) > 0) return false;
                if(len != dim_) return false;
                std::size_t r = size();   
                data_.insert(data_.end() , vec , vec + dim_);
                ids_.push_back(id);
                id2row[id] = r;
                return true;
                
            }

            std::size_t size() const {return ids_.size();}
            std::size_t dim()const{return dim_; }
            const float* row(std::size_t r) const {return data_.data() + r*dim_;}
            std::int64_t id_at(std::size_t r) const {return ids_[r];}


        private:
            std::size_t dim_;
            std::vector<float> data_;                          
            std::vector<std::int64_t> ids_;                  
            std::unordered_map<std::int64_t, std::size_t> id2row;
    };
} 