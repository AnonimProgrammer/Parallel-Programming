#include <iostream>
#include <vector>
#include <thread>
#include <mutex>

using namespace std;

mutex mtx;
condition_variable condVar;

void worker(int start, int end, vector<size_t>& fib, vector<bool>& isCompleted) {
    for (int i = start; i <= end; ++i) {
        {
            unique_lock<mutex> lck(mtx);
            condVar.wait(lck, [&] () { 
                return isCompleted[i - 1] && isCompleted[i - 2]; 
            });
        }
        fib[i] = fib[i - 1] + fib[i - 2];
        {
            lock_guard<mutex> lck(mtx);
            isCompleted[i] = true;
        }
        condVar.notify_all();
    }
}

int main(int argc, char** argv) {
    int n = atoi(argv[1]); 
    int p = atoi(argv[2]);

    vector<size_t> fib(n + 1);
    fib[0] = 0;
    if (n >= 1) fib[1] = 1;

    vector<bool> isCompleted(n + 1, false);
    isCompleted[0] = true;

    if (n >= 1) isCompleted[1] = true;

    vector<thread> threads;
    threads.reserve(p);

    int blockSize = (n - 1) / p + 1; 
    for (int i = 0; i < p; ++i) {
        int start = 2 + i * blockSize;
        int end = min(n, start + blockSize - 1);

        if (start > n) 
            break; 
        threads.emplace_back(worker, start, end, ref(fib), ref(isCompleted));
    }
    for (auto& t : threads) t.join();

    cout << "Fibonacci(" << n << ") = " << fib[n] << endl;
}
