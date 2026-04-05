/***
* Url-shortner -
* A. API Layer (C++ Server_)
* 1. Accept HTTP Requests
* 2. 2 Endpoints -
*  - POST/shorten
*  - GET/{shortCode}
*/

/**
 *
 * https://www.amazon.in/Refurbished-Smartphones-Computers-Accessories/b/ref=sv_b_0?ie=UTF8&node=1380459031
 */

/**
 *LAYER  1 - Core Logic
 * -  Generate Unique ID
 * - Convert ID into short strings
 * - Store in a db and retreive mapping
 */

/**
 * LAYER -2
 * - ShortCode ---> LongURL (direct you)
 * - In the Memory
 * - Can be replaced with a database
 */

/**
 * LAYER - 3 - INTERFACE
 * -  READ THE COMMAND FROM THE TERMINAL
 * - PRINT RESPONSES
 * - RECEIVE HTTP REQUEST
 * - SEND HTTP REQUEST
 */

/**
 * LAYER - 4 -(CORRECTNESS)
 * - HASH FUNCTION
 * - ID'S DON'T COLLIDE
 *
 */

/**
 *Un-ordered Map Works in C++
 * Insert or Delete and lookup using O(1)
 * Implement a HashMap.
 *
 * Un-ordered Pair - An Array of Linked-List of Pairs.
 * Pairs - They store a Key-value pair
 *
 * Std::unordered_map <key_data_type, value_data_type> name  {initial_values};
 *
 */

/***
 * FUNCTIONS OF AN UNORDERED MAP  -
 * BEGIN() -
 * END() -
 * [KEY] - RETURN THE VALUE ASSOCIATED WITH THE GIVEN KEY.
 * INSERT(PAIR) -
 * ERASE(KEY) - DELETE AN ELEMENT FROM - UNORDERED MAP
 * FIND(KEY)
 * CLEAR()
 * EMPTY()
 */

/**
 * ORDER OF ROUTE functions ==>
* svr.Post("/shorten", ...);
svr.Get("/search", ...);
svr.Get("/list", ...);
svr.Delete("/delete/...", ...);
svr.Get(R"(/(\w+))", ...);
svr.listen("0.0.0.0", 8080);
 *
 *
 */



#include <iostream>
#include <unordered_map>
#include <string>
#include <algorithm>
#include <fstream>
#include "cpp-httplib/httplib.h"

using namespace std;

/*
URL Shortener Layers

Layer 1: Core Logic
- Generate unique ID
- Convert ID to Base62 short code

Layer 2: Storage
- shortCode → longURL mapping (unordered_map)

Layer 3: Interface
- Terminal menu for user interaction

Layer 4: Persistence
- Save mappings to file
- Reload mappings when program starts
*/


int loadLastID() {
    ifstream file("id.txt");
    int id = 1;

    if (file >> id) {
        return id;
    }

    return 1;
}

void saveLastID(int id) {
    ofstream file("id.txt");
    file << id;
}
int uniqueIDGenerator() {
    static int currentID = loadLastID();   // LOAD from file

    int id = currentID;

    currentID++;

    saveLastID(currentID);                 // SAVE updated value

    return id;
}



// Base62 encoder
string generateBase62(int input) {

    const string base62 =
        "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";

    string result;

    if (input == 0)
        return "0";

    while (input > 0) {
        result += base62[input % 62];
        input /= 62;
    }

    reverse(result.begin(), result.end());
    return result;
}


// Save hashmap to file
void saveToFile(const unordered_map<string,string> &urlMap) {

    ofstream file("urls.txt");

    for (auto &pair : urlMap) {
        file << pair.first << "|" << pair.second << endl;
    }

    file.close();
}


// Load hashmap from file
void loadFromFile(unordered_map<string,string> &urlMap) {

    ifstream file("urls.txt");
    if (!file) {
        cout << "No existing file found. Starting fresh.\n";
        return;
    }
    string line;

    while (getline(file, line)) {

        size_t pos = line.find("|");

        if (pos == string::npos) continue;

        string code = line.substr(0, pos);
        string url = line.substr(pos + 1);

        urlMap[code] = url;
        cout << "Loaded: " << code << " -> " << url << endl;
    }

    file.close();
}


// Shorten URL
string shortURL(string longURL, unordered_map<string,string> &urlMap) {

    int id = uniqueIDGenerator();

    string shortcode = generateBase62(id);

    urlMap[shortcode] = longURL;

    return shortcode;
}


// Resolve short URL
string resolveURL(string shortCode, unordered_map<string,string> &urlMap) {

    auto it = urlMap.find(shortCode);

    if(it != urlMap.end()) {

        string url = it->second;

        cout << "Opening: " << url << endl;

        string command = "open " + url;   // macOS command
        cout << "Executing command: " << command << endl;
        system(command.c_str());

        return url;
    }

    cout << "❌ URL not found!\n";
    return "";
}


int main() {

    unordered_map<string,string> urlMap;

    // Load existing URLs
    loadFromFile(urlMap);

    httplib::Server svr;

    // POST /shorten
    svr.Post("/shorten", [&](const httplib::Request& req, httplib::Response& res) {
        string longUrl = req.body;
        string code;

// Check if alias is provided
if (req.has_param("alias")) {

    string alias = req.get_param_value("alias");

    // Check if alias already exists
    if (urlMap.find(alias) != urlMap.end()) {
        res.status = 400;
        res.set_content("Alias already taken", "text/plain");
        return;
    }

    code = alias;  // Use custom alias
}
else {
    // Generate normal short code
    code = generateBase62(uniqueIDGenerator());
}

// Store mapping
urlMap[code] = longUrl;
saveToFile(urlMap);
res.set_content("short.ly/" + code, "text/plain");
        saveToFile(urlMap);
        res.set_content("short.ly/" + code, "text/plain");
    });
    cout << "🚀 Server running at http://localhost:8080\n";
    // GET /{shortCode}
    svr.Get("/search", [&](const httplib::Request& req, httplib::Response& res) {

        if (!req.has_param("query")) {
            res.set_content("Provide query param", "text/plain");
            return;
        }

        string query = req.get_param_value("query");

        string result = "";

        for (auto &pair : urlMap) {
            if (pair.second.find(query) != string::npos) {
                result += pair.first + " -> " + pair.second + "\n";
            }
        }

        if (result.empty()) {
            res.set_content("No matching URLs found", "text/plain");
        } else {
            res.set_content(result, "text/plain");
        }
    });

    //GET route for - Listing
    svr.Get("/list", [&](const httplib::Request& req, httplib::Response& res) {

    string result = "";

    for (auto &pair : urlMap) {
        result += pair.first + " -> " + pair.second + "\n";
    }

    res.set_content(result, "text/plain");
});
    svr.Delete(R"(/delete/(\w+))", [&](const httplib::Request& req, httplib::Response& res) {

    string code = req.matches[1];

    if (urlMap.find(code) != urlMap.end()) {

        urlMap.erase(code);

        saveToFile(urlMap);

        res.set_content("Deleted successfully", "text/plain");

    } else {
        res.status = 404;
        res.set_content("URL not found", "text/plain");
    }
});
    svr.Get(R"(/(\w+))", [&](const httplib::Request& req, httplib::Response& res) {

    string code = req.matches[1];

    cout << "Received request for code: " << code << endl;

    auto it = urlMap.find(code);

    if (it != urlMap.end()) {

        cout << "Redirecting to: " << it->second << endl;

        // Increment click analytics
        //clickCount[code]++;

        // Redirect
        res.set_redirect(it->second);

    } else {
        res.status = 404;
        res.set_content("URL not found", "text/plain");
    }
});
    svr.listen("0.0.0.0", 8080);

    return 0;
}

