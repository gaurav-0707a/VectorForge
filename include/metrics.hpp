#pragma once
#include <cstddef>
#include <cmath>

namespace vf {

    enum class Metric { Euclidean, Dot, Cosine };
    
    inline float euclid_dist_sqr(const float* a, const float* b, std::size_t dim) {
        float euclid = 0;
        for(std::size_t i = 0 ; i < dim ; i++){
            float diff = (a[i] - b[i]);
            euclid += diff*diff;
        }
        return euclid;
    }

    inline float dot_product(const float* a, const float* b, std::size_t dim){
        float dot = 0;
        for(std::size_t i = 0 ; i < dim ; i++){
            float prod = a[i] * b[i];
            dot += prod;
        }
        return dot;
    }

    inline float cosine(const float* a, const float* b, std::size_t dim){
        float dot = 0;float maga = 0;float magb = 0;
        for(std::size_t i = 0 ; i < dim ; i++){
            float prod = a[i] * b[i];
            maga += a[i] * a[i];magb += b[i] * b[i];
            dot += prod;
        }
        if ((maga == 0.0f)||(magb == 0.0f)){ return 0.0f; }
        dot = (dot)/((std::sqrt(maga)) *(std::sqrt(magb)) );
        return dot;
    }

    inline float cost_euclid(const float* a, const float* b, std::size_t dim) {
    return euclid_dist_sqr(a, b, dim);
    }
    inline float cost_dot(const float* a, const float* b, std::size_t dim) {
        return -dot_product(a, b, dim);
    }
    inline float cost_cosine(const float* a, const float* b, std::size_t dim) {
        return 1.0f - cosine(a, b, dim);
    }

} 