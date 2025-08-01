Name: Jiale Fan 48299801

No used free extension: [ ] 24 hrs or [ ] 48 hrs

## UML class diagram：

---------------------------------          --------------------------
          UserInterface                          QueryEngine        
---------------------------------          --------------------------
 -queryEngine: unique_ptr        <-------> -indexer: DocumentIndexer
 -dataPath: string                                              
---------------------------------          --------------------------
 +UserInterface()                          +QueryEngine(dataPath: string)
 +initQueryEngine(path: string)            +searchByPersonName(name: string)
 +displayWelcomeMessage()                  +searchByOrgName(name: string)  
 +displayMainMenu(): int                   +searchByText(text: string)      
 +displaySearchTreeMenu(): int             +searchInPersonTreeFile(name: string)
 +handleUserInput()                        +searchInOrgTreeFile(name: string)
---------------------------------          +searchInTextTreeFile(word: string)
                  |                         --------------------------
--------------------------------------------------    /
                DocumentIndexer                 
--------------------------------------------------
 -data: Document                                
 -personsTree: AvlTree<string, vector<string>> 
 -orgsTree: AvlTree<string, vector<string>>    
 -textTree: AvlTree<string, map<string, int>>  
--------------------------------------------------
 +IndexData(const string&)                      
 +ParseDocument(const string&)                  
 +IndexPersons(const string&)                   
 +IndexOrgs(const string&)                      
 +IndexText(const string&)                      
 +getPersonsTree(): AvlTree<string, vector<string>>&
 +getOrgsTree(): AvlTree<string, vector<string>>&
 +gettextTree(): AvlTree<string, map<string, int>>&
 +stem(string): string                          
 +toLower(string&)                              
 +removePunctuation(string&)                    
 +isWord(const string&): bool                   
 +savePT(const string&)                         
 +saveOrgTree(const string&)                    
 +saveTextTree(const string&)                   
 +printDocumentInfo(const string&)  
+------------------------------------+
                |
                |
+------------------------------------+
             <<template>>           
    AvlTree<Keytype,valueType>           
+------------------------------------+
 - root: AvlNode*                  
+------------------------------------+
 + AvlTree()                       
 + ~AvlTree()                      
 + operator=(const AvlTree&):       
            AvlTree&               
 + contains(const Keytype&): bool   
 + isEmpty(): bool                  
 + printTreeSort(ostream&): void    
 + printTreeByLevel(ostream&): void 
 + prettyPrintTree(): void          
 + makeEmpty(): void                
 + remove(const Keytype&): void     
 + insertWithVector(const Keytype&, const valueType&): void    
 + searchIntree(const Keytype&): valueType               
 + insert(const Keytype&, const valueType&, AvlNode*): void            
 + insertTextTree(const Keytype&, const string&,const int&): void          
 + getRoot(): AvlNode*              
 + inOrderTraversal(Func): void     
+------------------------------------+

## Timeline 
| Task                          | Planned Completion | Actual Completion | Time Spent |
|-------------------------------|--------------------|-------------------|------------|
| UML design                    |         4.2        |        4.2        |    3hr     |
| AVLtree                       |         4.9        |        4.10       |    6hr     |
| DocumentIndexer-readJson file |         4.13       |        4.11       |    2hr     |
| DocumentIndexer-IndexToTree   |         4.16       |        4.18       |    11hr    |
| QueryEngine - searchInTree    |         4.20       |        4.20       |    10hr    |
| UserInterface                 |         4.22       |        4.22       |    6hr     |
| DocumentIndexer-TreeTofile    |         4.25       |        4.26       |    11hr    |
| QueryEngine - searchUseFile   |         4.28       |        4.28       |    8.5hr   |
| UserInterface - redesign      |         4.28       |        4.28       |    4hr     |

## Used Data Structures
-AVL Tree (used in DocumentIndexer-IndexToTree and QueryEngine-searchInTree): Time Complexity: O(log N) for insertion, deletion, and search operations.

-JSON (used in DocumentIndexer-readJson file and DocumentIndexer-TreeTofile): Time Complexity: O(N) for parsing and stringifying JSON data, where N is the number of elements in the JSON object.

-File (used in QueryEngine-searchUseFile): Time Complexity: O(N) for reading and writing to a file, where N is the number of elements in the file.

-Vector (used in QueryEngine-searchInTree for storing results): Time Complexity: O(1) for access, O(N) for insertion and deletion.

-Map (used in DocumentIndexer-IndexToTree for word-to-document mapping): Time Complexity: O(log N) for insertion, deletion, and search operations.


## User Documentation
*********************************************
* Main Menu                                 *
* 1. Search     (file)                      * 
* 2. Search     (tree)                      *
* 3. Exit                                   *
********************************************* 
            |
*********************************************
* Search Menu                               *
* 1. Search by person                       *
* 2. Search by organization                 *
* 3. Search by text                         *
* 4. Return to main menu                    *
*********************************************

## example queries with the results.
*********************************************
Welcome to JIALE's Search Engine 

*********************************************
* Main Menu                                 *
* 1. Search with file                       *
* 2. Search with tree                       *
* 3. Exit                                   *
*********************************************

Please enter your choice (1-3): 2
Note: This will rewrite the Tree-Files !!!
Enter the path to the data (Please wait after enter): /Users/fan/Desktop/archive
Initialization took: 860 seconds
*********************************************
* Search Menu                               *
* 1. Search by person                       *
* 2. Search by organization                 *
* 3. Search by text                         *
* 4. Return to main menu                    *
*********************************************

Please enter your choice (1-4): 3
Enter text: tesla
Top 15 results for text 'tesla':
************************************************************************************
Path: /Users/fan/Desktop/archive/2018_02_112b52537b67659ad3609a234388c50a/news_0014477.json frq (39)
File path: /Users/fan/Desktop/archive/2018_02_112b52537b67659ad3609a234388c50a/news_0014477.json
Title: A Tesla self-driving blind spot that few are focusing on
Published: 2018-02-08T16:12:00.000+02:00
UUID: 643e197153c115ad121291df26bdb2c4fffc4970
URL: https://www.cnbc.com/2018/02/08/a-tesla-self-driving-blind-spot-that-few-are-focusing-on.html
************************************************************************************
Path: /Users/fan/Desktop/archive/2018_02_112b52537b67659ad3609a234388c50a/news_0002017.json frq (34)
File path: /Users/fan/Desktop/archive/2018_02_112b52537b67659ad3609a234388c50a/news_0002017.json
Title: Exclusive - How Tesla's first truck charging stations will be built
Published: 2018-02-02T08:11:00.000+02:00
UUID: 74046f8a4386713086ffd320e965dc14bf768d43
URL: https://uk.reuters.com/article/uk-tesla-trucks-charging-exclusive/exclusive-how-teslas-first-truck-charging-stations-will-be-built-idUKKBN1FM0IE
************************************************************************************
Path: /Users/fan/Desktop/archive/2018_01_112b52537b67659ad3609a234388c50a/news_0046437.json frq (34)
File path: /Users/fan/Desktop/archive/2018_01_112b52537b67659ad3609a234388c50a/news_0046437.json
Title: Tesla employees say Gigafactory problems worse than known
Published: 2018-01-25T22:34:00.000+02:00
UUID: 413b0f52272e84256ebddf4621c93043a0d7e07b
URL: https://www.cnbc.com/2018/01/25/tesla-employees-say-gigafactory-problems-worse-than-known.html
************************************************************************************
Path: /Users/fan/Desktop/archive/2018_02_112b52537b67659ad3609a234388c50a/news_0006086.json frq (34)
File path: /Users/fan/Desktop/archive/2018_02_112b52537b67659ad3609a234388c50a/news_0006086.json
Title: Exclusive: How Tesla's first truck charging stations will be built
Published: 2018-02-02T13:05:00.000+02:00
UUID: 5178bf9c013e8c51a8b13bb29e68b9612bbbc3a9
URL: https://www.reuters.com/article/us-tesla-trucks-charging/exclusive-how-teslas-first-truck-charging-stations-will-be-built-idUSKBN1FM0I9
************************************************************************************
Path: /Users/fan/Desktop/archive/2018_02_112b52537b67659ad3609a234388c50a/news_0007830.json frq (34)
File path: /Users/fan/Desktop/archive/2018_02_112b52537b67659ad3609a234388c50a/news_0007830.json
Title: How Tesla's first truck charging stations will be built
Published: 2018-02-02T11:58:00.000+02:00
UUID: 67cf7d7e68cc562cb5c32a2a6f17542c91928481
URL: https://www.cnbc.com/2018/02/02/how-teslas-first-truck-charging-stations-will-be-built.html
************************************************************************************
Path: /Users/fan/Desktop/archive/2018_01_112b52537b67659ad3609a234388c50a/news_0049611.json frq (34)
File path: /Users/fan/Desktop/archive/2018_01_112b52537b67659ad3609a234388c50a/news_0049611.json
Title: Elon Musk’s Boring Company sold $3.5 million worth of flamethrowers
Published: 2018-01-29T12:40:00.000+02:00
UUID: 6a95f6e0f0b0a1d8809bf4e4733d8069d7efdc5f
URL: https://www.cnbc.com/2018/01/29/elon-musks-boring-company-sold-3-point-5-million-worth-of-flamethrowers.html
************************************************************************************
Path: /Users/fan/Desktop/archive/2018_02_112b52537b67659ad3609a234388c50a/news_0015192.json frq (23)
File path: /Users/fan/Desktop/archive/2018_02_112b52537b67659ad3609a234388c50a/news_0015192.json
Title: Tesla's losses grow on Model 3 delays
Published: 2018-02-07T19:31:00.000+02:00
UUID: 80dd847f40d22443d7f47b765028bb3828831617
URL: https://www.cnbc.com/2018/02/07/the-associated-press-teslas-losses-grow-on-model-3-delays.html
************************************************************************************
Path: /Users/fan/Desktop/archive/2018_01_112b52537b67659ad3609a234388c50a/news_0045134.json frq (23)
File path: /Users/fan/Desktop/archive/2018_01_112b52537b67659ad3609a234388c50a/news_0045134.json
Title: Tesla: Elon Musk Could Become World's Richest—With $0 Salary | Fortune
Published: 2018-01-23T02:00:00.000+02:00
UUID: b3dd0830d8311e75bb923fa508912a444760f884
URL: http://fortune.com/2018/01/23/tesla-elon-musk-worth-world-richest/
************************************************************************************
Path: /Users/fan/Desktop/archive/2018_02_112b52537b67659ad3609a234388c50a/news_0042437.json frq (22)
File path: /Users/fan/Desktop/archive/2018_02_112b52537b67659ad3609a234388c50a/news_0042437.json
Title: Tesla delays, tax credit concerns spur sales of Chevy Bolts
Published: 2018-02-17T03:08:00.000+02:00
UUID: ed3ba7864cd5289b1e63f52f7b7f3db522469ae5
URL: https://in.reuters.com/article/tesla-model3-bolt/tesla-delays-tax-credit-concerns-spur-sales-of-chevy-bolts-idINKCN1G102N
************************************************************************************
Path: /Users/fan/Desktop/archive/2018_02_112b52537b67659ad3609a234388c50a/news_0034701.json frq (22)
File path: /Users/fan/Desktop/archive/2018_02_112b52537b67659ad3609a234388c50a/news_0034701.json
Title: Tesla delays, tax credit concerns spur sales of Chevy Bolts
Published: 2018-02-16T23:07:00.000+02:00
UUID: 074679c2898fedc5f9b0eeb6a598c170a4e7924f
URL: https://uk.reuters.com/article/us-tesla-model3-bolt/tesla-delays-tax-credit-concerns-spur-sales-of-chevy-bolts-idUKKCN1G02F3
************************************************************************************
Path: /Users/fan/Desktop/archive/2018_02_112b52537b67659ad3609a234388c50a/news_0037491.json frq (22)
File path: /Users/fan/Desktop/archive/2018_02_112b52537b67659ad3609a234388c50a/news_0037491.json
Title: Tesla delays, tax credit concerns spur sales of Chevy Bolts
Published: 2018-02-16T23:01:00.000+02:00
UUID: bd5a0a0d2d1993e88aecc878d5212010142db1bc
URL: https://www.reuters.com/article/us-tesla-model3-bolt/tesla-delays-tax-credit-concerns-spur-sales-of-chevy-bolts-idUSKCN1G02F3
************************************************************************************
Path: /Users/fan/Desktop/archive/2018_01_112b52537b67659ad3609a234388c50a/news_0041286.json frq (20)
File path: /Users/fan/Desktop/archive/2018_01_112b52537b67659ad3609a234388c50a/news_0041286.json
Title: Tesla sets massive stock awards for Musk based on boosting market value
Published: 2018-01-24T00:04:00.000+02:00
UUID: b78d586e23071295b3fefa492660d008f0a7d1e4
URL: https://uk.reuters.com/article/us-tesla-ceo/tesla-says-ceo-musk-to-get-paid-only-when-company-performs-well-idUKKBN1FC0VN
************************************************************************************
Path: /Users/fan/Desktop/archive/2018_02_112b52537b67659ad3609a234388c50a/news_0038465.json frq (20)
File path: /Users/fan/Desktop/archive/2018_02_112b52537b67659ad3609a234388c50a/news_0038465.json
Title: Tesla delays, tax credit concerns spur sales of Chevy Bolts
Published: 2018-02-16T23:01:00.000+02:00
UUID: b3f6b8985e6ccb01feb93e736415cda7144e8fa5
URL: https://www.cnbc.com/2018/02/16/reuters-america-tesla-delays-tax-credit-concerns-spur-sales-of-chevy-bolts.html
************************************************************************************
Path: /Users/fan/Desktop/archive/2018_02_112b52537b67659ad3609a234388c50a/news_0016621.json frq (20)
File path: /Users/fan/Desktop/archive/2018_02_112b52537b67659ad3609a234388c50a/news_0016621.json
Title: UPDATE 4-Tesla sticks by Model 3 target, warns spending could rise in 2018
Published: 2018-02-08T00:37:00.000+02:00
UUID: 1eb7e669f4a5f386cd3a39d1c9dbf4f2221fdb42
URL: https://www.cnbc.com/2018/02/07/reuters-america-update-4-tesla-sticks-by-model-3-target-warns-spending-could-rise-in-2018.html
************************************************************************************
Path: /Users/fan/Desktop/archive/2018_02_112b52537b67659ad3609a234388c50a/news_0016480.json frq (20)
File path: /Users/fan/Desktop/archive/2018_02_112b52537b67659ad3609a234388c50a/news_0016480.json
Title: Tesla Earnings: What We Hope to Learn From Elon Musk | Fortune
Published: 2018-02-07T15:56:00.000+02:00
UUID: 701d0705ba1b7f106678c05c31f97a603b249169
URL: http://fortune.com/2018/02/07/tesla-fourth-quarter-earnings-what-to-watch-for/
************************************************************************************
Search took: 0 seconds
*********************************************
* Search Menu                               *
* 1. Search by person                       *
* 2. Search by organization                 *
* 3. Search by text                         *
* 4. Return to main menu                    *
*********************************************

Please enter your choice (1-4): 2
Enter organization's name: us
Results for organization 'us':
************************************************************************************
Path: /Users/fan/Desktop/archive/2018_02_112b52537b67659ad3609a234388c50a/news_0039083.json
File path: /Users/fan/Desktop/archive/2018_02_112b52537b67659ad3609a234388c50a/news_0039083.json
Title: UPDATE 1-Asia Morning Call-Global Markets
Published: 2018-02-19T05:11:00.000+02:00
UUID: bc686f85cb37285977c1835b755a93ccb6a4ffc2
URL: https://www.reuters.com/article/morningcall/update-1-asia-morning-call-global-markets-idUSL4N1Q80CV
************************************************************************************
Path: /Users/fan/Desktop/archive/2018_02_112b52537b67659ad3609a234388c50a/blogs_0003807.json
File path: /Users/fan/Desktop/archive/2018_02_112b52537b67659ad3609a234388c50a/blogs_0003807.json
Title: Apple vows to cut its $163 billion in net cash to 'zero'
Published: 2018-02-02T19:17:00.000+02:00
UUID: 2c655daddd8f04f3d4a4d08afd909632eb869cec
URL: https://www.cnbc.com/2018/02/02/apple-vows-to-cut-its-163-billion-in-net-cash-to-zero.html
************************************************************************************
Search took: 0 seconds
*********************************************
* Search Menu                               *
* 1. Search by person                       *
* 2. Search by organization                 *
* 3. Search by text                         *
* 4. Return to main menu                    *
*********************************************

Please enter your choice (1-4): 3
Enter text: kkkkkkkkkkk
No results found for text 'kkkkkkkkkkk'.
Search took: 0 seconds
*********************************************
* Search Menu                               *
* 1. Search by person                       *
* 2. Search by organization                 *
* 3. Search by text                         *
* 4. Return to main menu                    *
*********************************************

## Statistics for indexing all documents and timing.
Timer used for Timing:
Output:
Enter the path to the data (Please wait after enter): /Users/fan/Desktop/archive
Initialization took: 860 seconds.

## Testes 


==42770==
==42770== HEAP SUMMARY:
==42770==
in use at exit: 0 bytes in 0 blocks
==42770==
==42770==
total heap usage: 101 allocs, 101 frees, 76,408 bytes allocated
==42770== All heap blocks were freed -- no leaks are possible
==42770==
=42770=- For lists of detected and suppressed errors, rerun with: -s ==42770== ERROR SUMMARY: 0 errors from 0 contexts (suppressed: 0 from 0)
