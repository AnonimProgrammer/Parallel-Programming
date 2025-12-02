#include <future>
#include <thread>
#include <iostream>
#include <random>
#include <chrono>
#include <vector>

size_t accumulator(size_t start, size_t end){
    size_t partial = 0;
    for(size_t i = start; i < end; i++){
        partial += i;
    }
    return partial;
}

int main(int argc, char** argv){
    size_t n = atoi(argv[1]);
    size_t p = atoi(argv[2]);

    std::vector<std::future<size_t>> workers;
    workers.reserve(p);
    for (size_t id = 0; id < p; id++){
        size_t start = id * (n / p);
        size_t end = (id + 1) * (n / p);
        if (id == p - 1) end = n + 1;

        std::cout<< "Thread #" << id << ": " << start << " .. " << end << std::endl;
        workers.emplace_back(std::async(accumulator, start, end));

    }
    size_t total = 0;
    for(size_t id = 0; id < p; id++){
        total += workers[id].get();
    }
    std::cout<<"Total = "<< total << "; Exact= " << n*(n+1)/2 << std::endl;

}