#include "include/search.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

string cleanToken(const string& token) {
  // TODO student
  string cleanToken = "";
  string lowerToken = "";
  int count = 0;

  if (token == "") {
    return "";
  }

  for (int i = 0; i < token.size(); ++i) {
    if (isalpha(token[i])) {
      count += 1;
    }
  }

  if (count == 0) {
    return "";
  }
  
  int start = 0;
  int end = token.size() - 1;

  while(start < end && ispunct(token[start])) {
    start ++;
  }

  while (end > start && ispunct(token[end])) {
    end --;
  }

  cleanToken = token.substr(start, end - start + 1);

  for (char c: cleanToken) {
    lowerToken += tolower(c);
  }
  
  return lowerToken;
}



set<string> gatherTokens(const string& text) {
  // TODO student

  string word = "";
  set<string> tokens;
  for (int i = 0; i < text.size(); ++i) {
    if (!isspace(text[i])) {
      word += text[i];
    }
    else {
      if (!word.empty()) {
        string cleanWord = cleanToken(word);
        tokens.insert(cleanWord);
        word = "";
      }
    }
  }

  if (!word.empty()) {
    word = cleanToken(word);
    tokens.insert(word);
  }

  if (tokens.count("") == 1) {
    tokens.erase("");
  }

  return tokens;
}


int buildIndex(const string& filename, map<string, set<string>>& index) {
  set<string>words;
  string token;
  string url;
  int pageCount = 0;

  ifstream inFile(filename);

  if (!inFile.is_open()) {
    cout << "Invalid filename." << endl;
    return 0;
  }

  while (getline(inFile, url)) {
    getline(inFile, token);

    words = gatherTokens(token);
    
    for (const auto& token : words) {
      index[token].emplace(url);
    }

    pageCount += 1;
    }

  inFile.close();

  return pageCount;
}



set<string> findQueryMatches(const map<string, set<string>>& index,
                             const string& sentence) {
  
  istringstream inSS(sentence);
  string token;

  set<string> queries;
  bool firstToken = true;

  while (inSS >> token) {
    string cleanedToken = cleanToken(token);
    char modifier = ' ';

    if (token[0] == '+') {
      modifier = '+';
      cleanedToken = cleanToken(token.substr(1));
    }
    else if (token[0] == '-'){
      modifier = '-';
      cleanedToken = cleanToken(token.substr(1));
    }

    auto it = index.find(cleanedToken);
    set<string> matches;
    if (it != index.end()) {
      matches = it -> second;
    }

    if (firstToken) {
      queries = matches;
      firstToken = false;
    }
    else {
      if (modifier == ' ') {
        set<string> placeholder;
        set_union(queries.begin(), queries.end(), matches.begin(), matches.end(), inserter(placeholder, placeholder.begin()));
        queries.swap(placeholder);
      }
      else if (modifier == '+') {
        set<string> intersected;
        set_intersection(queries.begin(), queries.end(), matches.begin(), matches.end(), inserter(intersected, intersected.begin()));
        queries.swap(intersected);
      }
      else if (modifier == '-') {
        set<string> difference;
        set_difference(queries.begin(), queries.end(), matches.begin(), matches.end(), inserter(difference, difference.begin()));
        queries.swap(difference);
      }
    }
    
  }
  return queries;

}


void searchEngine(const string& filename) {
  // TODO student

  map<string, set<string>> index;
  string inputQuery;

  int numPages = buildIndex(filename, index);
  cout << "Stand by while building index..." << endl;
  
  
  cout << "Indexed " << numPages << " pages containing " << index.size() << " unique terms" << endl;

  do {
    cout << "\nEnter query sentence (press enter to quit):" << endl;
    getline(cin, inputQuery);

    if (inputQuery.empty()) {
      break;
    }

    set<string> results = findQueryMatches(index, inputQuery);
    cout << "Found " << results.size() << " matching pages" << endl;
    for (const string& url : results) {
      cout << url << endl;
    }
  } while(true);

  cout << "Thank you for searching!" << endl;
 }
