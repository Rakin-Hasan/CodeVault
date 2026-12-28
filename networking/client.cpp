#include "net.hpp"
#include <iostream>

using namespace std;

int main() {
    try {
        auto server = connectTo("127.0.0.1", 8080);

        cout << "Connected to server\n";

    } catch (const exception& e) {
        cerr << e.what() << '\n';
        return 1;
    }
}