#include <iostream> 
#include <thread>

using namespace std;

void display(int value) {
    cout << "New Thread Argument = <" << value << ">" << endl;
}

int main() {
    int value = 10;

    thread th(display, value);
    th.join();

    cout << "Finished!" << endl;
    return 0;
}