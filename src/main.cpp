#include <iostream>
#include "CommandHandler.h"
using namespace std;

int main()
{
    string command;

    cout << "==============================" << endl;
    cout << "       Welcome to CodeVault   " << endl;
    cout << "==============================" << endl;

    CommandHandler handler;

    handler.handleCommand();

    return 0;
}