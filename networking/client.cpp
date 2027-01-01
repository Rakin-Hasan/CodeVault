#include "net.hpp"
#include "wire.hpp"

#include <iostream>

using namespace std;

int main(int argc, char* argv[]) {

    try {

        string ip = "127.0.0.1";
        string message;

        if (argc > 1)
            ip = argv[1];

        if (argc > 2) {

            if (string(argv[2]) == "--binary")
                message = string("A\0B", 3);
            else
                message = argv[2];

        } else {

            cout << "Enter a message: ";
            getline(cin, message);
        }

        auto server = connectTo(ip, 8080);

        cout << "Connected to server" << endl;

        sendFrame(server.get(), message);

        cout << "Sent " << message.size() << " bytes" << endl;

        string reply = recvFrame(server.get(), MAX_BUNDLE);

        if (reply != message) {

            cerr << "Error: Received message does not match" << endl;

            return 1;
        }

        cout << "Echo verified: "
             << reply.size()
             << " bytes"
             << endl;

    } catch (const exception& e) {

        cerr << e.what() << endl;

        return 1;
    }

    return 0;
}