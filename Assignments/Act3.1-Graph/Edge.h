# pragma once
#include <string>

using namespace std;

template <typename T>
struct Edge {
    T source;
    T target;
    int weight;
    Edge() : source(), target(), weight(0) {};
};