#include <iostream>
#include <chrono>
#include <future>
#include <thread>
#include <random>


using namespace std;

int print_with_delay(char c) {
	
	default_random_engine dre(c);
	uniform_int_distribution<int> rnd(10, 1000);
	
	for(int i = 0; i < 10; i++) {
		cout.put(c).flush();
		this_thread :: sleep_for(std::chrono::milliseconds(rnd(dre)));
	}
	
	return c; 
}

int func1() {
	return print_with_delay('-');
}

int func2() {
	return print_with_delay(':');
}

int main(int argc, char** argv) {
	
	future<int> task1 { async(func1) };
	
	int task2 = func2();
	
    int result = task1.get() + task2;
    cout << "Result = " << result << endl;
    
}
