#include <iostream>
#include <ctime>
#include <vector>
#include <unordered_map>
#include <string>
#include <algorithm>
#include <queue>

using namespace std;

struct Post {
    string content;
    time_t timestamp;

    Post(string content) {
        this->content = content;
        timestamp = time(nullptr);
    }
};

struct TreeNode {
    Post post;
    TreeNode* left;
    TreeNode* right;
    int height;

    TreeNode(Post post) : post(post), left(nullptr), right(nullptr), height(1) {}
};

class AVLTree {
private:
    TreeNode* root;

    int height(TreeNode* node) {
        return node ? node->height : 0;
    }

    int getBalance(TreeNode* node) {
        return node ? height(node->left) - height(node->right) : 0;
    }

    TreeNode* rightRotate(TreeNode* y) {
        TreeNode* x = y->left;
        TreeNode* T2 = x->right;

        x->right = y;
        y->left = T2;

        y->height = max(height(y->left), height(y->right)) + 1;
        x->height = max(height(x->left), height(x->right)) + 1;

        return x;
    }

    TreeNode* leftRotate(TreeNode* x) {
        TreeNode* y = x->right;
        TreeNode* T2 = y->left;

        y->left = x;
        x->right = T2;

        x->height = max(height(x->left), height(x->right)) + 1;
        y->height = max(height(y->left), height(y->right)) + 1;

        return y;
    }

    TreeNode* insert(TreeNode* node, Post pst) {
        if (!node) return new TreeNode(pst);

        if (pst.timestamp < node -> post.timestamp)
            node->left = insert(node -> left, pst);
        else
            node->right = insert(node -> right, pst);

        node->height = 1 + max(height(node->left), height(node->right));
        int balance = getBalance(node);

        if (balance > 1 && pst.timestamp < node->left->post.timestamp)
            return rightRotate(node);

        if (balance < -1 && pst.timestamp > node->right->post.timestamp)
            return leftRotate(node);

        if (balance > 1 && pst.timestamp > node->left->post.timestamp) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        if (balance < -1 && pst.timestamp < node->right->post.timestamp) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }


    //reverse inorder
    void SortByTime(TreeNode* node, vector<Post>& result, int& n) {
        if (!node || n == 0) return;

        SortByTime(node->right, result, n);
        if (n != 0) {
            result.push_back(node->post);
            if (n > 0) n--;
        }
        SortByTime(node->left, result, n);
    }

public:
    AVLTree() : root(nullptr) {}

    void insert(Post p) {
        root = insert(root, p);
    }

    vector<Post> userRecentPosts(int n) {
        vector<Post> result;
        SortByTime(root, result, n);
        
        return result;
    }
};

struct User {
    string username;
    AVLTree posts;

    User(string username) : username(username) {}
};

class Graph {
private:
    vector<string> users;  //idx -> username
    vector<vector<int>> adj;  //adj[i] → indices of friends

    int getIndex(const string& u) {
        for (int i = 0; i < users.size(); ++i) {
            if (users[i] == u)
                return i;
        }
        return -1; 
    }

public:
    void addVertex(const string& u) {
        if (getIndex(u) == -1) {
            users.push_back(u);
            adj.push_back({});
        }
    }

    void addEdge(const string& u, const string& v) {
        int uindex = getIndex(u);
        int vindex = getIndex(v);

        if (uindex == -1 || vindex == -1) {
            cout << "one or both users do not exist" << endl;
            return;
        }

        bool foundU = false, foundV = false;

        for (int friendIndex : adj[uindex]) {
            if (friendIndex == vindex) {
                foundU = true;
                break;
            }
        }
        for (int friendIndex : adj[vindex]) {
            if (friendIndex == uindex) {
                foundV = true;
                break;
            }
        }

        if (!foundU){
            adj[uindex].push_back(vindex);
        }
        if (!foundV) {
            adj[vindex].push_back(uindex);
        }

        sort(adj[uindex].begin(), adj[uindex].end());
        sort(adj[vindex].begin(), adj[vindex].end());
    }

    bool hasVertex(const string& u) {
        return getIndex(u) != -1;
    }

    bool areFriends(const string& u, const string& v) {
        int uindex = getIndex(u);
        int vindex = getIndex(v);
        
        if (uindex == -1 || vindex == -1){
            return false;
        }

        bool exists = false;
        for (int i = 0; i < adj[uindex].size(); i++) {
            if (adj[uindex][i] == vindex) { 
                exists = true;
                break;
            }
        }
        return exists;
    }

    vector<string> getFriends(const string& u) {
        vector<string> result;

        int uindex = getIndex(u);

        if (uindex == -1) {
            return result;
        }
        for (int friendIndex : adj[uindex]) {
            result.push_back(users[friendIndex]);
        }
        return result;
    }
};



class SocialNet {
private:
    Graph network;
    unordered_map<string, User*> users;


    string toLowerCase(const string& s) {
        string res = s;
        transform(res.begin(), res.end(), res.begin(), ::tolower);
        return res;
    }

public:
    void adduser(const string& username) {
        string name = toLowerCase(username);

        if (!network.hasVertex(name)){
            network.addVertex(name);
            
            users[name] = new User(name);
            
            cout << "user added succesfully" << endl;
        }
        else{
            cout << "user already exist" << endl;
        }
    }
    
    
    void addfriend(const string& username1, const string& username2){
        string name1 = toLowerCase(username1);
        string name2 = toLowerCase(username2);

        if (!network.hasVertex(name1) && !network.hasVertex(name2)){
            cout << "Both the users do not exist" << endl;
            return;
        }
        if (!network.hasVertex(name1)){
            cout << "Username " << name1 << " do not exist" << endl;
            return;
        }
        if (!network.hasVertex(name2)){
            cout << "Username " << name2 << " do not exist" << endl;
            return;
        }
        
        if (name1 == name2){
            cout << "Error: both the username are same" << endl;
            return;
        }
        
        if (network.areFriends(name1, name2)){
            cout << "usernames " << name1 << " and " << name2 << " are already friends" << endl;
            return;
        }
        
        network.addEdge(name1, name2);
        cout << name1 << " and " << name2 << " are now friends" << endl;
        
    }
    

    void listFriends(const string& name){
        string username = toLowerCase(name);

        if (!network.hasVertex(username)) {
            cout << "User not found" << endl;
            return;
        }
        
        vector <string> fri = network.getFriends(username);
        
        if (fri.empty()){
            cout << "user has not any friends yet" << endl;
            return;
        }

        sort(fri.begin(), fri.end());
        
        cout << "friends of " << username << " are listed below:" << endl;
        int i=1;
        for(string f : fri){
            cout << i++ << ") " << f << endl;
        }
    }


    void suggestFriends(const string &username, int n){
        string name = toLowerCase(username);

        if (!network.hasVertex(name)){
            cout << "user do not exist" << endl;
            return;
        }
        
        if (n == 0){
            return;
        }
        if (n < 0){
            cout << "the value of N cannot be negative" << endl;
            return;
        }
        
        unordered_map<string, int> directFriend;
        
        for (string f : network.getFriends(name)){
            directFriend[f] = 1;
        }
        
        unordered_map<string, int> mutualcount;
        
        for (string f : network.getFriends(name)){
            for (string fof : network.getFriends(f)){
                
                if (fof != name && !directFriend[fof]){
                    mutualcount[fof]++;
                }
            }
        }
        
        vector<pair<string, int>> suggestions;
        for (auto &it : mutualcount){
            suggestions.push_back(it);
        }
        
        sort(suggestions.begin(), suggestions.end(), [](auto &a, auto &b){
            if (a.second != b.second){
                return a.second > b.second;
            }
            
            return a.first < b.first;
        });
        
        if (suggestions.empty()){
            cout << "no one to suggest" << endl;
            return;
        }
        
        cout << "friend suggestions for " << name << " are listed below:" << endl;
        int count = 1;
        int i = 1;
        for (auto &s : suggestions){
            if (count <= n){
                cout << i << ") " << s.first << " (" << s.second << " mutual friends)" << endl;
                i++;
            }
            else{
                break;
            }
            count++;
        }
    }


    void degreeOfSep(const string &username1, const string &username2){
        string name1 = toLowerCase(username1);
        string name2 = toLowerCase(username2);

        if (!network.hasVertex(name1) && !network.hasVertex(name2)){
            cout << "Both the users do not exist" << endl;
            return;
        }
        if (!network.hasVertex(name1)){
            cout << "Username " << name1 << " do not exist" << endl;
            return;
        }
        if (!network.hasVertex(name2)){
            cout << "Username " << name2 << " do not exist" << endl;
            return;
        }
        
        if (name1 == name2){
            cout << "degree of sep = " << 0 << endl;
            return;
        }
        
        unordered_map<string, int> dist;
        queue <string> q;
        
        q.push(name1);
        dist[name1] = 0;
        
        while (!q.empty()){
            string curr = q.front();
            q.pop();
            
            vector <string> friends = network.getFriends(curr);
            for (string f : friends) {
                if (dist.find(f) == dist.end()) { 
                    dist[f] = dist[curr] + 1;
                    if (f == name2) {
                        cout << "degree of sep = " << dist[f] << endl;
                        return;
                    }
                    q.push(f);
                }
            }
        }
        
        cout << "disconnected users" << endl;
        cout << "degree of seperation = -1" << endl;
    }


    void addpost(const string& name, const string& newpost) {
        string username = toLowerCase(name);
        
        if (!network.hasVertex(username)){
            cout << "User not found" << endl;
            return;
        }
        
        users[username] -> posts.insert(Post(newpost));
        cout << "post added succesfully by " << username << endl;
    }
    
    
    void outputPosts(const string& name, int n){
        string username = toLowerCase(name);

        if (!network.hasVertex(username)){
            cout << "user not found" << endl;
            return;
        }

        if (n == -1){
            n = 9999999;  //show all post
        }
        
        vector <Post> posts = users[username] -> posts.userRecentPosts(n);
        
        if (posts.empty()){
            cout << "User has not posted anything" << endl;
            return;
        }
        
        cout << username << " recent posts are listed below:" << endl;
        int i=1;
        for (auto &p : posts){
            cout << i << ") " << p.content << endl;
            i++;
        }
    }
 
    
    void processCommands(){
        string line;
        
        while (true){
            getline(cin, line);
            
            if (line.empty()){
                continue;
            }
            if (line == "EXIT"){
                break;
            }
            
            string command = "";
            int i = 0;

            while (i < line.size() && line[i] == ' ') i++;

            while (i < line.size() && line[i] != ' '){
                command += line[i];
                i++;
            }
            
            // skip all spaces
            while (i < line.size() && line[i] == ' '){
                i++;
            }
            
            if (command == "ADD_USER"){         
                string username = "";
                
                while (i < line.size() && line[i] != ' '){
                    username += line[i];
                    i++;
                }
                
                // skip trailing spaces
                while (i < line.size() && line[i] == ' '){
                    i++;
                }
                
                if (username.empty()){
                    cout << "username cannot be empty" << endl;
                    continue;
                }
                if (i < line.size()){
                    cout << "username cannot have spaces" << endl;
                    continue;
                }
                
                username = toLowerCase(username);
                adduser(username);
            }
            
            else if (command == "ADD_FRIEND") {
                string username1 = "";
                string username2 = "";
    
                while (i < line.size() && line[i] != ' '){ 
                    username1 += line[i];
                    i++;
                }
                while (i < line.size() && line[i] == ' '){
                    i++;
                }
    
                while (i < line.size() && line[i] != ' '){
                    username2 += line[i];
                    i++;
                }       
                while (i < line.size() && line[i] == ' ')
                    i++;
    
                if (username1.empty() || username2.empty()) {
                    cout << "none of username can be empty" << endl;
                    continue;
                }
                if (i < line.size()) {
                    cout << "too many arguments for ADD_FRIEND" << endl;
                    continue;
                }
                
                username1 = toLowerCase(username1);
                username2 = toLowerCase(username2);

                addfriend(username1, username2);
            }
            
            else if (command == "LIST_FRIENDS") {
                string username = "";

                while (i < line.size() && line[i] != ' '){
                    username += line[i];
                    i++;
                }
                while (i < line.size() && line[i] == ' ') i++;
    
                if (username.empty()) {
                    cout << "username cannot be empty" << endl;
                    continue;
                }
                if (i < line.size()) {
                    cout << "invalid username (extra input after username)" << endl;
                    continue;
                }
                
                username = toLowerCase(username);
                listFriends(username);
            }
            
            else if (command == "ADD_POST") {
                string username = "";
                string content = "";

                while (i < line.size() && line[i] != ' '){
                    username += line[i];
                    i++;
                }
                while (i < line.size() && line[i] == ' ') i++;

                while (i < line.size()) {
                    content += line[i];
                    i++;
                }
                if (username.empty()) {
                    cout << "username cannot be empty" << endl;
                    continue;
                }
                if (content.empty()) {
                    cout << "Post content cannot be empty" << endl;
                    continue;
                }

                if (content.front() == '"' && content.back() == '"')
                    content = content.substr(1, content.size() - 2);
                else {
                    cout << "Post content must be enclosed in quotes" << endl;
                    continue;
                }

                username = toLowerCase(username);
                addpost(username, content);
            }

            else if (command == "DEGREES_OF_SEPARATION") {
                string username1 = "";
                string username2 = "";

                while (i < line.size() && line[i] != ' '){
                    username1 += line[i];
                    i++;
                }

                while (i < line.size() && line[i] == ' ') i++;
                
                while (i < line.size() && line[i] != ' '){
                    username2 += line[i];
                    i++;
                }

                while (i < line.size() && line[i] == ' ') i++;
                

                if (username1.empty() || username2.empty()) {
                    cout << "none of the usernames can be empty" << endl;
                    continue;
                }
                if (i < line.size()) {
                    cout << "Too many arguments for DEGREES_OF_SEPARATION" << endl;
                    continue;
                }
                username1 = toLowerCase(username1);
                username2 = toLowerCase(username2);

                degreeOfSep(username1, username2);
            }

            else if (command == "OUTPUT_POSTS"){
                string username = "";
                string numstr = "";

                while (i < line.size() && line[i] != ' '){
                    username += line[i];
                    i++;
                }
                while (i < line.size() && line[i] == ' ') i++;

                while (i < line.size() && isdigit(line[i])){
                    numstr += line[i];
                    i++;
                }
                while (i < line.size() && line[i] == ' ') i++;
                
                if (username.empty()){
                    cout << "username cannot be empty" << endl;
                    continue;
                }
                if (numstr.empty()){
                    cout << "please give the value of N as well" << endl;
                    continue;
                }
                if (i < line.size()){
                    cout << "too many arguments for OUTPUT_POSTS" << endl;
                    continue;
                }

                int n = stoi(numstr);
                username = toLowerCase(username);

                outputPosts(username, n);
            }


            else if (command == "SUGGEST_FRIENDS"){
                string username = "";
                string numstr = "";

                while (i < line.size() && line[i] != ' '){
                    username += line[i];
                    i++;
                }
                while (i < line.size() && line[i] == ' ') i++;

                if (line[i] == '-'){
                    cout << "the value of N cannot be negative" << endl;
                    continue;
                }

                while (i < line.size() && isdigit(line[i])){
                    numstr += line[i];
                    i++;
                }
                while (i < line.size() && line[i] == ' ') i++;
                
                if (username.empty()){
                    cout << "username cannot be empty" << endl;
                    continue;
                }
                if (numstr.empty()){
                    cout << "please give the value of N as well" << endl;
                    continue;
                }
                if (i < line.size()){
                    cout << "too many arguments for SUGGEST_FRIENDS" << endl;
                    continue;
                }

                int n = stoi(numstr);
                username = toLowerCase(username);
                suggestFriends(username, n);
            }

            else {
                cout << "Unknown command: " << command << endl;
            }
        }
    }
};


int main() {
    SocialNet s;

    s.processCommands();

    return 0;
}