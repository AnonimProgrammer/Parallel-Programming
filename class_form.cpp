#include <iostream>
#include <chrono>
#include <future>
#include <thread>
#include <random>

using namespace std;

class Counter {
    private:
        char c;
        int count;
    public:
        explicit Counter(char ch, int number) {
            c = ch;
            count = number;
        }
        
        void print_with_delay() {
            default_random_engine dre(c);
	        uniform_int_distribution<int> rnd(10, 1000);
	
	        for(int i = 0; i < count; i++) {
		       cout.put(c).flush();
		       this_thread :: sleep_for(std::chrono::milliseconds(rnd(dre)));
	        }
        }
        
        
        void operator()() const {
            default_random_engine dre(c);
	        uniform_int_distribution<int> rnd(10, 1000);
	
	        for(int i = 0; i < count; i++) {
		       cout.put(c).flush();
		       this_thread :: sleep_for(std::chrono::milliseconds(rnd(dre)));
	        }
        }
        
};

int main(int argc, char** argv) {
	
	Counter obj {'.', 10};
	
	future<void> task { async(&Counter::print_with_delay, &obj) };
	task.wait();
    
}
