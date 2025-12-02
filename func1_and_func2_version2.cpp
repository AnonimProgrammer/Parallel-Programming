#include <iostream>
#include <chrono>
#include <future>
#include <thread>
#include <random>

using namespace std;

int print_with_delay(char c, int n) {
	
	default_random_engine dre(c);
	uniform_int_distribution<int> rnd(10, 1000);
	
	for(int i = 0; i < n; i++) {
		cout.put(c).flush();
		this_thread :: sleep_for(std::chrono::milliseconds(rnd(dre)));
	}
	
	return c; 
}

int main(int argc, char** argv) {
	
	future<int> task1 { async(print_with_delay, '.', 20) };
	future<int> task2 { async(print_with_delay,'+', 10) };
	
    int result = task1.get() + task2.get();
    cout << "Result = " << result << endl;
    
}
