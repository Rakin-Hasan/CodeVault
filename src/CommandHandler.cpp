#include <iostream>
#include <filesystem>
#include <fstream>
#include "CommandHandler.h"
using namespace std;
namespace fs = std::filesystem;
CommandHandler::CommandHandler()
{
    commands["help"] = "Display available commands";
    commands["init"] = "Initialize repository";
    commands["status"] = "Display repository status";
    commands["exit"] = "Exit CodeVault";

    commandActions["help"] = &CommandHandler::displayHelp;
    commandActions["init"] = &CommandHandler::initializeRepository;
    commandActions["status"] = &CommandHandler::showStatus;
}

void CommandHandler::handleCommand()
{
    string command;

    while(true)
    {
        cout << "\nCodeVault> ";
        getline(cin, command);

        if(command == "exit")
        {
            cout << "Shutting Down CodeVault..." << endl;
            break;
        }
        
        processCommand(command);
    }
}

void CommandHandler::processCommand(const string& command)
{
    auto it = commandActions.find(command);

    if(it == commandActions.end())
    {
        cout << "Unknown command: " << command << endl;
    }
    else
    {
        (this->*(it->second))();
    }
}

void CommandHandler::displayHelp()
{
    cout << "\nAvailable commands:" << endl;

    for(const auto& command : commands)
    {
        cout << "  " << command.first << " - " << command.second << endl;
    }
}

void CommandHandler::showStatus()
{
    cout << "Status command recognized." << endl;
}

void CommandHandler::initializeRepository()
{
    fs::path repositoryPath = fs::current_path() / ".codevault";
    fs::path objectsPath = repositoryPath / "objects";
    fs::path refsPath = repositoryPath / "refs";
    fs::path headsPath = refsPath / "heads";

    if(fs::is_directory(repositoryPath))
    {
    cout << "Repository already exists!" << endl;
    return;
    }

    cout << "Repository path: " << repositoryPath << endl;

    fs::create_directory(repositoryPath);
    fs::create_directory(objectsPath);
    fs::create_directory(refsPath);
    fs::create_directory(headsPath);

    ofstream headFile(repositoryPath / "HEAD");
    headFile << "ref: refs/heads/main";
    headFile.close();
}