#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
#include <unordered_map>
#include <queue>
#include <algorithm>
using namespace std;

struct Post {
    string content;
    int time;
    Post(string c, int t) : content(c),time(t) {}
};

struct AVLNode {
    Post data;
    AVLNode*left;
    AVLNode*right;
    int height;
    AVLNode(Post p) : data(p),left(nullptr),right(nullptr),height(1) {}
};

int getheight(AVLNode* node) {
    if (node == nullptr) return 0;
    return node->height;
}

AVLNode* rightrotate(AVLNode* y) {
    AVLNode* x = y -> left;
    AVLNode* T2 = x -> right;
    x -> right = y;
    y -> left = T2;
    y -> height = max(getheight(y -> left),getheight(y -> right)) + 1 ;
    x -> height = max(getheight(x -> left),getheight(x -> right)) + 1 ;
    return x;
}

AVLNode* leftrotate(AVLNode* y) {
    AVLNode* x = y -> right;
    AVLNode* T2 = x -> left;
    x -> left = y;
    y -> right = T2;
    y -> height = max(getheight(y -> left),getheight(y -> right)) + 1 ;
    x -> height = max(getheight(x -> left),getheight(x -> right)) + 1 ;
    return x;
}

int getbalance(AVLNode* node) {
    if (node == nullptr) return 0;
    return getheight(node->left) - getheight(node->right);
}

AVLNode* insertPost(AVLNode* node,Post post){
    if (node == nullptr) return new AVLNode(post);
    if (post.time < node->data.time) {
        node->left = insertPost(node->left,post);
    }
    else if (post.time > node->data.time) {
        node->right = insertPost(node->right,post);
    }
    else {
        return node;
    }

    node -> height = 1 + max (getheight(node -> left), getheight(node -> right));
    int balance = getbalance(node);

    if (balance > 1 && post.time < (node -> left -> data).time) {
        return rightrotate(node);
    }
    if (balance < -1 && post.time > (node -> right -> data).time) {
        return leftrotate(node);
    }
    if (balance > 1 && post.time > (node -> left -> data).time) {
        node -> left = leftrotate(node -> left);
        return rightrotate(node);
    }
    if (balance < -1 && post.time < (node -> right -> data).time) {
        node -> right = rightrotate(node -> right);
        return leftrotate(node);
    }
    return node;
}

void PrintRecentPosts(AVLNode* root,int &N) {
    if ( !root || N == 0) return;
    PrintRecentPosts(root -> right,N);
    if ( N > 0) {
        cout << (root->data).content << endl;
        N--;
    }
    PrintRecentPosts(root -> left,N);
}

struct User {
    string name;
    unordered_set<string> friends;
    AVLNode* posts = nullptr;
    int postCounter = 0;
    User(string name): name(name), posts(nullptr), postCounter(0) {}
};

unordered_map<string, User*> network;

void addUser(string name) {
    transform(name.begin(), name.end(), name.begin(), ::tolower);
    if (network.count(name)) cout << "User already exists\n";
    else network[name] = new User(name);
}

void addFriend(string u1, string u2) {
    transform(u1.begin(), u1.end(), u1.begin(), ::tolower);
    transform(u2.begin(), u2.end(), u2.begin(), ::tolower);
    if (!network.count(u1) || !network.count(u2)) return;
    network[u1]->friends.insert(u2);
    network[u2]->friends.insert(u1);
}

void listFriends(string name) {
    transform(name.begin(), name.end(), name.begin(), ::tolower);
    if (!network.count(name)) return;
    for (auto& f : network[name]->friends)
        cout << f << " ";
    cout << endl;
}

void suggestFriends(string username, int N) {
    transform(username.begin(), username.end(), username.begin(), ::tolower);
    if (!network.count(username)) return;
    User* u = network[username];
    unordered_map<string,int> mutualCount;
    for (auto& friendName : u->friends) {
        for (auto& fof : network[friendName]->friends) {
            if (fof == username) continue;
            if (u->friends.count(fof)) continue;
            mutualCount[fof]++;
        }
    }
    vector<pair<string,int>> candidates(mutualCount.begin(), mutualCount.end());
    sort(candidates.begin(), candidates.end(), [](auto &a, auto &b){
        if (a.second == b.second) return a.first < b.first;
        return a.second > b.second;
    });
    int count = 0;
    for (auto& p : candidates) {
        if (N != 0 && count >= N) break;
        cout << p.first << " (" << p.second << " mutual)" << endl;
        count++;
    }
}

int degreesOfSeparation(string u1, string u2) {
    transform(u1.begin(), u1.end(), u1.begin(), ::tolower);
    transform(u2.begin(), u2.end(), u2.begin(), ::tolower);
    if (!network.count(u1) || !network.count(u2)) return -1;
    if (u1 == u2) return 0;
    queue<pair<string,int>> q;
    unordered_set<string> visited;
    q.push({u1, 0});
    visited.insert(u1);
    while (!q.empty()) {
        auto [cur, dist] = q.front(); q.pop();
        for (auto& f : network[cur]->friends) {
            if (visited.count(f)) continue;
            if (f == u2) return dist + 1;
            visited.insert(f);
            q.push({f, dist + 1});
        }
    }
    return -1;
}

void addPost(string username, string content) {
    transform(username.begin(), username.end(), username.begin(), ::tolower);
    if (!network.count(username)) return;
    User* u = network[username];
    u->postCounter++;
    u->posts = insertPost(u->posts, Post(content, u->postCounter));
}

void outputPosts(string username, int N) {
    transform(username.begin(), username.end(), username.begin(), ::tolower);
    if (!network.count(username)) return;
    User* u = network[username];
    if (N == -1) N = u->postCounter;
    PrintRecentPosts(u->posts, N);
}

int main() {
    string cmd;
    while (cin >> cmd) {
        if (cmd == "ADD") {
            string sub; cin >> sub;
            if (sub == "USER") {
                string name; cin >> name;
                addUser(name);
            } else if (sub == "FRIEND") {
                string a,b; cin >> a >> b;
                addFriend(a,b);
            } else if (sub == "POST") {
                string name;
                cin >> name;
                string content;
                getline(cin, content);
                size_t start = content.find('"');
                size_t end = content.rfind('"');
                if (start != string::npos && end != string::npos && end > start) {
                    string postContent = content.substr(start + 1, end - start - 1);
                    addPost(name, postContent);
                } else {
                    cout << "Invalid post format." << endl;
                }
            }
        } else if (cmd == "LIST") {
            string sub; cin >> sub;
            if (sub == "FRIENDS") {
                string name; cin >> name;
                listFriends(name);
            }
        } else if (cmd == "OUTPUT") {
            string sub; cin >> sub;
            if (sub == "POSTS") {
                string name; int N;
                cin >> name >> N;
                outputPosts(name, N);
            }
        } else if (cmd == "SUGGEST") {
            string sub; cin >> sub;
            if (sub == "FRIENDS") {
                string name; int N;
                cin >> name >> N;
                suggestFriends(name, N);
            }
        } else if (cmd == "DEGREESOFSEPARATION") {
            string u1, u2; cin >> u1 >> u2;
            int sep = degreesOfSeparation(u1, u2);
            if (sep == -1)
                cout << " -1 " << endl;
            else
                cout << sep << endl;
        }
    }
}
