#include <iostream>
#include <vector>

class HashTable {
    class Node {
    public:
        std::string key; 
        int data; 
        Node* next; 

        Node(const std::string &key, const int &data) 
        : key(key), data(data) {
            next = nullptr; 
        }
    };

    static const size_t SIZE = 7;
    Node* dataMap[SIZE];

    int hash(std::string key) {
        int hash = 0; 
        for(int i = 0; i < key.length(); i++) {
            int acsiiValue = int(key[i]); 
            hash = (hash + acsiiValue * 23) % SIZE; 
        }
        return hash; 
    }

public:
    HashTable() {
        for(int i = 0; i < SIZE; i++) {
            dataMap[i] = nullptr;
        }
    }

    void printHash() {
        for(int i = 0; i < SIZE; i++) {
            std::cout << i << ": ";
            if(dataMap[i]) {
                Node* temp = dataMap[i]; 
                while(temp) { 
                    std::cout << '{' << temp->key << ": " << temp->data << "}\t"; 
                    temp = temp->next; 
                }
            }
            std::cout << '\n';
        }
    }

    void set(std::string key, int data) {
        int index = hash(key); 

        Node* newNode = new Node(key, data);

        if(dataMap[index] == nullptr) 
            dataMap[index] = newNode; 
        else {
            Node* temp = dataMap[index]; 

            while(temp->next) 
                temp = temp->next; 

            temp->next = newNode; 
        }
    }

    int get(std::string key) {
        int index = hash(key); 
        Node* temp = dataMap[index]; 
        
        while(temp) {
            if(temp->key == key)
                return temp->data; 

            temp = temp->next; 
        }

        return 0; 
    }

    std::vector<std::string> key() {
        std::vector<std::string> allKeys; 

        for(int i = 0; i < SIZE; i++) {
            Node* temp = dataMap[i]; 

            while(temp) { 
                allKeys.emplace_back(temp->key); 
                temp = temp->next;  
            }
        } 

        return allKeys;
    }

    ~HashTable() {
        for(int i = 0; i < SIZE; i++) {
            Node* head = dataMap[i]; 
            
            while(head) {
                Node* temp = head;  
                head = head->next;
                delete temp;  
            }
        } 
    }
}; 
