#ifndef COMMANDHANDLER_H
#define COMMANDHANDLER_H

#include <string>
#include <map>

class CommandHandler
{
    private:
            using CommandFunction = void (CommandHandler::*)();

            std::map<std::string, std::string> commands;
            std::map<std::string, CommandFunction> commandActions;

            void displayHelp();
            void showStatus();
            void initializeRepository();

    public:
            CommandHandler();

            void handleCommand();
            void processCommand(const std::string& command);
};
#endif