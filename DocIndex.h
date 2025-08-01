#ifndef DOCINDEX_H
#define DOCINDEX_H

#include <iostream>
#include <cctype>
#include <string>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <vector>
#include "rapidjson/istreamwrapper.h"
#include "rapidjson/document.h"
#include "AVL_Tree.h"
#include "porter2_stemmer.h"

using namespace rapidjson;
using namespace std;
namespace fs = std::filesystem;

class DocumentIndexer
{
private:
    Document data;
    AvlTree<string, vector<string>> personsTree;
    AvlTree<string, vector<string>> orgsTree;
    AvlTree<string, map<string, int>> textTree;

public:
    void IndexData(const std::string &path)
    {
        for (const auto &entry : std::filesystem::recursive_directory_iterator(path))
        {
            if (entry.path().extension() == ".json")
            {
                ParseDocument(entry.path()); // open each file and index to tree.
            }                                // open folder until reaches jaon file.
        }

        savePT("PersonTree.csv");
        saveOrgTree("OrgTree.csv");
        saveTextTree("TextTree.csv");
        // save the trees to file after ParseDocment.
    }
    void ParseDocument(const string &file_path)
    {
        ifstream file(file_path);
        if (file.is_open())
        {
            IStreamWrapper isw(file);
            data.ParseStream(isw);
            IndexPersons(file_path);
            IndexOrgs(file_path);
            IndexText(file_path);
        }
        else
        {
            cerr << "Error opening file: " << file_path << endl;
        }
    }

    void IndexPersons(const string &file_path)
    {
        auto person_name = data["entities"]["persons"].GetArray(); // get name from json file
        for (const auto &person : person_name)
        {
            string name = person["name"].GetString();
            vector<string> path;
            path.push_back(file_path); // save path as the first element in a vector.
            toLower(name);
            removePunctuation(name);
            if (!isWord(name))
            {
                continue;
            }
            personsTree.insertWithVector(name, path); // insert to tree
        }
    }

    void IndexOrgs(const string &file_path)
    {
        const auto &org_name = data["entities"]["organizations"].GetArray();
        for (const auto &org : org_name)
        {
            string name = org["name"].GetString();

            vector<string> path;
            path.push_back(file_path);
            toLower(name);
            removePunctuation(name);
            if (!isWord(name))
            {
                continue;
            }
            orgsTree.insertWithVector(name, path);
        }
    }

    void IndexText(const string &file_path)
    {
        string text = data["text"].GetString();
        stringstream ss(text);
        string word;
        int cnt = 1; // initailize the cnt = 1 which is the frq of the word.

        while (ss >> word)
        {

            string word2 = stem(word);
            toLower(word2);
            removePunctuation(word2);
            if (!isWord(word2))
            {
                continue;
            }

            textTree.insertTextTree(word2, file_path, cnt);
        }
    }

    AvlTree<string, vector<string>> &getPersonsTree()
    {
        return personsTree;
    }

    AvlTree<string, vector<string>> &getOrgsTree()
    {
        return orgsTree;
    }

    AvlTree<string, map<string, int>> &gettextTree()
    {
        return textTree;
    }

    string stem(string SingleWord)
    {

        Porter2Stemmer::trim(SingleWord);
        Porter2Stemmer::stem(SingleWord);
        return SingleWord;
    } // this function stems every single word;

    void toLower(string &input)
    {
        transform(input.begin(), input.end(), input.begin(), ::tolower);
    }

    void removePunctuation(string &input)
    {
        input.erase(std::remove_if(input.begin(), input.end(), [](char c)
                                   { return !std::isalpha(c); }),
                    input.end());
    }
    bool isWord(const string &input)
    {
        if (input.empty())
        {
            return false;
        }
        if (input.length() == 1)
        {
            return false;
        }

        for (const char &c : input)
        {
            if (::isdigit(c))
            {
                return false;
            }
        }
        return true;
    }

    void savePT(const string &outputFilePath)
    {
        ofstream outputFile(outputFilePath);
        if (outputFile.is_open())
        {
            personsTree.inOrderTraversal([&](const string &key, const vector<string> &paths)
                                         {
                                         outputFile << key;
                                         int count = 0;
                                         for (const auto &path : paths)
                                         {
                                             if (count >= 15)
                                             {
                                                 break;
                                             }
                                             outputFile << ',' << path;
                                             count++;
                                         } // store to the file in the way of : name,path,path,path
                                         outputFile << '\n'; });
            outputFile.close();
        }
        else
        {
            cerr << "Error opening output file: " << outputFilePath << endl;
        }
    }

    void saveOrgTree(const string &outputFilePath)
    {
        ofstream outputFile(outputFilePath); // open a file
        if (outputFile.is_open())
        {
            orgsTree.inOrderTraversal([&](const string &key, const vector<string> &paths)
                                      {
                                      outputFile << key;
                                      int count = 0;
                                      for (const auto &path : paths)
                                      {
                                          if (count >= 15)
                                          {
                                              break;
                                          }
                                          outputFile << ',' << path; 
                                          count++;
                                      }// store to the file in the way of : name,path,path,path
                                      outputFile << '\n'; });
            outputFile.close();
        }
        else
        {
            cerr << "Error opening output file: " << outputFilePath << endl;
        }
    }

    void saveTextTree(const string &outputFilePath)
    {
        ofstream outputFile(outputFilePath);
        if (outputFile.is_open())
        {
            textTree.inOrderTraversal([&](const string &key, const map<string, int> &data)
                                      {
                                      outputFile << key;
                                      int count = 0;
                                      for (const auto &[path, count_val] : data)
                                      {
                                          if (count >= 15)
                                          {
                                              break;
                                          }
                                          outputFile << ',' << path << ',' << count_val;
                                          count++;
                                      } // store to the file in the way of : word,path,frq,path,frq,path,frq
                                      outputFile << '\n'; });
            outputFile.close();
        }
        else
        {
            cerr << "Error opening output file: " << outputFilePath << endl;
        }
    }

    void printDocumentInfo(const string &file_path)
    {
        ifstream file(file_path);
        if (file.is_open())
        {
            IStreamWrapper isw(file);
            Document document;
            document.ParseStream(isw);

            cout << "File path: " << file_path << endl;
            cout << "Title: " << document["title"].GetString() << endl;
            cout << "Published: " << document["published"].GetString() << endl;
            cout << "UUID: " << document["uuid"].GetString() << endl;
            cout << "URL: " << document["url"].GetString() << endl;
            cout << "************************************************************************************" << endl;
        }
        else
        {
            cerr << "Error opening file: " << file_path << endl;
        }
    }
};

#endif // DOCINDEX_H
