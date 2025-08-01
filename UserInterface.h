#ifndef USERINTERFACE_H
#define USERINTERFACE_H
#include <iostream>
#include <string>
#include <memory>
#include <chrono>
#include "QueryEngine.h"

using namespace std;

class UserInterface
{
private:
    unique_ptr<QueryEngine> queryEngine; // unique_ptr is a smart pointer that provides automatic memory management
    // unique_ptr cannot be copied, only moved.
    string dataPath;

public:
    UserInterface()
    {
    }

    void initQueryEngine(const string &path)
    {
        queryEngine = make_unique<QueryEngine>(path);
    }
    /*  The initQueryEngine function creates a new instance of 
        the QueryEngine class by passing a file path as a parameter 
        and stores it in a smart pointer unique_ptr.*/

    void displayWelcomeMessage() // only used at beginning 
    {
        cout << "*********************************************\n";
        cout << "Welcome to JIALE's Search Engine \n"
             << endl;
    }

   int displayMainMenu()
{
    string input;
    int choice;
    while (true)
    {
        cout << "*********************************************\n";
        cout << "* Main Menu                                 *\n";
        cout << "* 1. Search  (file)                         *\n";
        cout << "* 2. Search  (tree)                         *\n";
        cout << "* 3. Exit                                   *\n";
        cout << "*********************************************\n\n";
        cout << "Please enter your choice (1-3): ";
        getline(cin, input);

        if (input.length() == 1 && input[0] >= '1' && input[0] <= '3')
        {
            choice = stoi(input);
            break;
        }
        else
        {
            cout << "Invalid choice, please try again.\n";
        }
    }
    return choice;
}

int displaySearchTreeMenu()
{
    string input;
    int choice;
    while (true)
    {
        cout << "*********************************************\n";
        cout << "* Search Menu                               *\n";
        cout << "* 1. Search by person                       *\n";
        cout << "* 2. Search by organization                 *\n";
        cout << "* 3. Search by text                         *\n";
        cout << "* 4. Return to main menu                    *\n";
        cout << "*********************************************\n\n";
        cout << "Please enter your choice (1-4): ";
        getline(cin, input);

        if (input.length() == 1 && input[0] >= '1' && input[0] <= '4')
        {
            choice = stoi(input);
            break;
        }
        else
        {
            cout << "Invalid choice, please try again.\n";
        }
    }
    return choice;
}


    void handleUserInput()
    {
        int mainMenuChoice;

        displayWelcomeMessage();

        while ((mainMenuChoice = displayMainMenu()) != 3)
        {
            switch (mainMenuChoice)
            {
            case 1:
            {
                int searchMenuChoice;
                while ((searchMenuChoice = displaySearchTreeMenu()) != 4)
                {
                    string input;
                    switch (searchMenuChoice)
                    {
                    case 1:
                        cout << "Enter person's name: ";
                        getline(cin, input);
                        queryEngine->searchInPersonTreeFile(input);
                        break;
                    case 2:
                        cout << "Enter organization's name: ";
                        getline(cin, input);
                        queryEngine->searchInOrgTreeFile(input);
                        break;
                    case 3:
                        cout << "Enter text: ";
                        getline(cin, input);
                        queryEngine->searchInTextTreeFile(input);
                        break;
                    default:
                        cout << "Invalid choice, please try again.\n";
                        break;
                    }
                }
                break;
            }
            case 2:
            {
                cout << "Note: This will rewrite the Tree-Files !!!\n";
                cout << "Enter the path to the data (Please wait after enter): ";
                getline(cin, dataPath);

                // Record start time
                auto startTime = chrono::steady_clock::now();
                // Initialize QueryEngine
                initQueryEngine(dataPath);

                // Record end time
                auto endTime = chrono::steady_clock::now();

                // Calculate time taken for initialization
                auto duration = chrono::duration_cast<chrono::seconds>(endTime - startTime);
                cout << "Initialization took: " << duration.count() << " seconds" << endl;

                int searchMenuChoice;
                while ((searchMenuChoice = displaySearchTreeMenu()) != 4)
                {
                    string input;
                    switch (searchMenuChoice)
                    {
                    case 1:

                        cout << "Enter person's name: ";
                        getline(cin, input);

                        // Record start time
                        startTime = chrono::steady_clock::now();

                        // Search
                        queryEngine->searchByPersonName(input);

                        // Record end time
                        endTime = chrono::steady_clock::now();

                        // Calculate time taken for search
                        duration = chrono::duration_cast<chrono::seconds>(endTime - startTime);
                        cout << "Search took: " << duration.count() << " seconds" << endl;
                        break;
                    case 2:
                        cout << "Enter organization's name: ";
                        getline(cin, input);

                        // Record start time
                        startTime = chrono::steady_clock::now();

                        // Search
                        queryEngine->searchByOrgName(input);

                        // Record end time
                        endTime = chrono::steady_clock::now();

                        // Calculate time taken for search
                        duration = chrono::duration_cast<chrono::seconds>(endTime - startTime);
                        cout << "Search took: " << duration.count() << " seconds" << endl;
                        break;
                    case 3:
                        cout << "Enter text: ";
                        getline(cin, input);

                        // Record start time
                        startTime = chrono::steady_clock::now();

                        // Search
                        queryEngine->searchByText(input);

                        // Record end time
                        endTime = chrono::steady_clock::now();

                        // Calculate time taken for search
                        duration = chrono::duration_cast<chrono::seconds>(endTime - startTime);
                        cout << "Search took: " << duration.count() << " seconds" << endl;
                        break;
                    default:
                        cout << "Invalid choice, please try again.\n";
                        break;
                    }
                }
                break;
            }
            case 3:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice, please try again.\n";
                break;
            }
        }
    }
};

#endif // USERINTERFACE_H
