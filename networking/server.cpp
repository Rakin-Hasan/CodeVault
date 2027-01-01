#include "net.hpp"
#include "wire.hpp"

#include <iostream>

using namespace std;

int main(int argc, char* argv[]) {

    try {

        string ip = "127.0.0.1";

        if (argc > 1)
            ip = argv[1];

        auto listener = listenOn(ip, 8080);

        cout << "Server listening on " << ip << ":8080" << endl;
        cout << "Waiting for client..." << endl;

        auto client = acceptClient(listener.get());

        cout << "Client connected" << endl;

        string message = recvFrame(client.get(), MAX_BUNDLE);

        cout << "Received " << message.size() << " bytes: ";

        for (unsigned char c : message) {
            if (c >= 32 && c <= 126)
                cout << c;
            else
                cout << '.';
        }

        cout << endl;

        sendFrame(client.get(), message);

        cout << "Message echoed successfully" << endl;

    } catch (const exception& e) {

        cerr << e.what() << endl;

        return 1;
    }

    return 0;
}