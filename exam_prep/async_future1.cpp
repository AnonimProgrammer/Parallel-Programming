#include <iostream>
#include <future>

using namespace std;

int main() {
    future<int> future = async(launch::async, [] {
        return 42;
    });
    int number = future.get();

    cout << "Number returned by future: " << number << endl;
}