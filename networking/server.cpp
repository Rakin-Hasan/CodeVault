#include "net.hpp"
#include <iostream>

using namespace std;

int main() {
    try {
        auto listener = listenOn("127.0.0.1", 8080);

        cout << "Waiting for a client" << endl;

        auto client = acceptClient(listener.get());

        cout << "Client connected\n";

    } catch (const exception& e) {
        cerr << e.what() << '\n';
        return 1;
    }
}