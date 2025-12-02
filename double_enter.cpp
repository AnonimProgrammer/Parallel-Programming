#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>

using namespace std;

mutex mtx;
condition_variable condVar;

void producer(stop_token token, bool& running) {
    while (!token.stop_requested()) {
        {
            unique_lock<mutex> lck(mtx);
            condVar.wait(lck, [&] {
                return running || token.stop_requested();
            });
        }
        if (token.stop_requested()) return;
        cout << '.' << flush;
        this_thread::sleep_for(50ms);
    }
}

int main() {
    bool running = true;

    jthread p1(producer, ref(running));
    jthread p2(producer, ref(running));
    jthread p3(producer, ref(running));

    while (true) {
        string dummy;
        getline(cin, dummy);  
        {
            lock_guard<mutex> lock(mtx);
            running = !running;     
        }
        condVar.notify_all(); 

        cout << (running ? "Running...\n" : "Paused...\n");
    }
}
