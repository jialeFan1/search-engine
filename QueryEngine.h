#ifndef QUERYENGINE_H
#define QUERYENGINE_H

#include <iostream>
#include <string>
#include <map>
#include "DocIndex.h"
#include "AVL_Tree.h"

using namespace std;

class QueryEngine
{
private:
    DocumentIndexer indexer;

public:
    QueryEngine(const string &dataPath)
    {
        indexer.IndexData(dataPath); /* constructor that takes a string 
        parameter dataPath representing the path to the directory containing the data to be indexed. 
        It creates a DocumentIndexer object and indexes the data.*/
    }

    void searchByPersonName(const string &name) /* A method that takes a string parameter name representing a person's name to be searched for in the index. It searches the index for the name in the personsTree and prints the results.*/
    {
        auto results = indexer.getPersonsTree().searchIntree(name);
        if (!results.empty())
        {
            cout << "Results for person '" << name << "':\n";
            cout << "************************************************************************************" << endl;
            for (size_t i = 0; i < results.size(); ++i)
            {
                if (i >= 15)
                    break;
                cout << "Path: " << results.at(i) << endl;
                indexer.printDocumentInfo(results.at(i));
            }
        }
        else
        {
            cout << "No results found for person '" << name << "'." << endl;
        }
    }

    void searchByOrgName(const string &name)
    {
        auto results = indexer.getOrgsTree().searchIntree(name);
        if (!results.empty())
        {
            cout << "Results for organization '" << name << "':\n";
            cout << "************************************************************************************" << endl;
            for (size_t i = 0; i < results.size(); ++i)
            {
                if (i >= 15)
                    break;
                cout << "Path: " << results.at(i) << endl;
                indexer.printDocumentInfo(results.at(i));
            }
        }
        else
        {
            cout << "No results found for organization '" << name << "'." << endl;
        }
    }

    void searchByText(const string &text)
    {
        // Tokenize the input sentence into words
        stringstream ss(text);
        string word;
        vector<string> words; 

        while (ss >> word)
        {
            words.push_back(word);
        }

        // Use a map to store the file path and the sum of counts
        map<string, int> filePathSums;
        // Search for each word in the tree and update the filePathSums and filePathFlags
        for (const auto &word : words)
        {
            auto results = indexer.gettextTree().searchIntree(word);
            for (const auto &entry : results)
            {
                filePathSums[entry.first] += entry.second;
                // entry.first is the file path
                // entry.second is the count of occurrences of the search query word
            }
        }

        // Convert the map to a vector for sorting
        vector<pair<string, int>> filePathCounts;
        // Print the sorted results
        for (const auto &entry : filePathSums)
        {
            filePathCounts.push_back(entry);
        }

        if (filePathCounts.empty())
        {
            cout << "No results found for text '" << text << "'." << endl;
            return;
        }

        // Sort the filePathCounts vector in descending order based on count
        sort(filePathCounts.begin(), filePathCounts.end(),
             [](const pair<string, int> &a, const pair<string, int> &b)
             {
                 return a.second > b.second;
             });

        // Print the first 15 results
        cout << "Top 15 results for text '" << text << "':\n";
        cout << "************************************************************************************" << endl;
        int count = 0;
        for (const auto &result : filePathCounts)
        {
            if (count >= 15)
                break;
            cout << "Path: " << result.first << " frq (" << result.second << ")" << endl;
            indexer.printDocumentInfo(result.first);
            count++;
        }
    }

    void searchInPersonTreeFile(string name)
    {
        ifstream personTreeFile("PersonTree.csv");
        if (!personTreeFile.is_open())
        {
            cerr << "Error opening person tree file" << endl;
            return;
        }

        string line;
        int count = 0;
        cout << "Results for person '" << name << "':\n";
        cout << "************************************************************************************" << endl;

        while (getline(personTreeFile, line))
        {
            stringstream lineStream(line);
            string keyword;
            getline(lineStream, keyword, ',');

            if (keyword == name)
            {
                string filePath;
                while (getline(lineStream, filePath, ',') && count < 15)
                {
                    if (filePath.substr(filePath.find_last_of('.') + 1) == "json")
                    {
                        cout << "Path: " << filePath << endl;
                        indexer.printDocumentInfo(filePath);
                        count++;
                    }
                }
            }
        }
        personTreeFile.close();
    }

    void searchInOrgTreeFile(string name)
    {
        ifstream orgTreeFile("OrgTree.csv");
        if (!orgTreeFile.is_open())
        {
            cerr << "Error opening organization tree file" << endl;
            return;
        }

        string line;
        int count = 0;
        cout << "Results for organization '" << name << "':\n";
        cout << "************************************************************************************" << endl;

        while (getline(orgTreeFile, line) && count < 15)
        {
            stringstream lineStream(line);
            string keyword;
            getline(lineStream, keyword, ',');

            if (keyword == name)
            {
                string filePath;
                while (getline(lineStream, filePath, ',') && count < 15)
                {
                    if (filePath.substr(filePath.find_last_of('.') + 1) == "json")
                    {
                        cout << "Path: " << filePath << endl;
                        indexer.printDocumentInfo(filePath);
                        count++;
                    }
                }
            }
        }
        orgTreeFile.close();
    }

    void searchInTextTreeFile(const string &word)
    {
        ifstream textTreeFile("TextTree.csv");
        if (!textTreeFile.is_open())
        {
            cerr << "Error opening text tree file" << endl;
            return;
        }

        string line;
        int count = 0;
        cout << "Results for text '" << word << "':\n";
        cout << "************************************************************************************" << endl;

        while (getline(textTreeFile, line) && count < 15)
        {
            stringstream lineStream(line);
            string keyword;
            getline(lineStream, keyword, ',');

            if (keyword == word)
            {
                string filePath;
                while (getline(lineStream, filePath, ',') && count < 15)
                {
                    if (filePath.substr(filePath.find_last_of('.') + 1) == "json")
                    {
                        cout << "Path: " << filePath << endl;
                        indexer.printDocumentInfo(filePath);
                        count++;
                    }
                }
            }
        }
        textTreeFile.close();
    }
};

#endif // QUERYENGINE_H
