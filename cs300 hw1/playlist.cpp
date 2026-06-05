#include <iostream>
#include <string>
#include <sstream>
using namespace std;

struct Node {
	int songId;
	string songName;
	string artistName;
	int duration;
	int playCount;
	Node* next;
	Node* prev;
};

struct Playlist {
	Playlist() : head(nullptr), tail(nullptr), currentSong(nullptr), playlistSize(0) {}
	Node* head;
	Node* tail;
	Node* currentSong;
	int playlistSize;
};

Node* songbyId(Playlist& pl, int id){
	if (!pl.head) return nullptr;
	Node* cur = pl.head;
	for (int i = 0; i < pl.playlistSize; i++) {
		if (cur->songId == id) return cur;
		cur = cur->next;
	}
	return nullptr;

}

void ADD (Playlist & pl, int Id, const string& name, const string& artist, int dur ){
	if (songbyId(pl, Id)) {
		cout << "Song already exists." << endl;
		return;
	}
	Node* node = new Node();
	node->songId = Id;
	node->songName = name;
	node->artistName = artist;
	node->duration = dur;
	node->playCount = 0;
	node->next = nullptr;
	node->prev = nullptr;

	if (!pl.head) {
		pl.head = node;
		pl.tail = node;
		node ->next = node;
		node ->prev = node;
	}
	else {
		node->prev = pl.tail;
		node->next = pl.head;
		pl.tail -> next = node;
		pl.head -> prev = node;
		pl.tail = node;
	}
	pl.playlistSize++;
	cout << "Song added." << endl;
}

void REMOVE (Playlist& pl, int id){
    if (!pl.head){
        cout << "Playlist is empty." << endl;
        return; 
    }
	Node* node = songbyId(pl, id);
	if (!node) {
		cout << "Not found." << endl;
		return;
	}
	if (pl.playlistSize == 1) {
		pl.currentSong = nullptr;
		pl.head = nullptr;
		pl.tail = nullptr;
	} 
	else {
		if (pl.currentSong == node) pl.currentSong = node->next;
		node -> prev -> next = node -> next;
		node -> next -> prev = node -> prev;
		if (pl.head == node) pl.head = node -> next;
		if (pl.tail == node) pl.tail = node -> prev;
			
	} 
	delete node;
	pl.playlistSize--;
	cout << "Song removed." << endl;		
}

void PLAY(Playlist &pl, int Id) {
	Node *node = songbyId(pl, Id);
	if (!node) {
		cout << "Not found." << endl;
		return;
	}
	pl.currentSong = node;
	node->playCount++;
	cout << "Playing: " << node->songName << endl;

}
void NEXT(Playlist &pl) {
	if (!pl.currentSong) {
		cout << "No song is currently playing." << endl;
		return;
	}
	pl.currentSong = pl.currentSong -> next;
	pl.currentSong->playCount++;
	cout << "Playing: " << pl.currentSong->songName << endl;

}
void PREV(Playlist &pl) {
	if (!pl.currentSong) {
		cout << "No song is currently playing." << endl;
		return;
	}
	pl.currentSong = pl.currentSong -> prev;
	pl.currentSong->playCount++;
	cout << "Playing: " << pl.currentSong->songName << endl;
}
void MOVE_AFTER(Playlist &pl, int Ida, int Idb) {
	Node *nodeA = songbyId(pl, Ida);
	Node *nodeB = songbyId(pl,Idb);
	if (!nodeA || !nodeB) {
		cout << "Not found." << endl;
		return;
	}
	if (nodeA == nodeB ||  pl.playlistSize < 2 ||  nodeB->next == nodeA) {
		cout << "Move ignored." << endl;
		return;
	}
	nodeA -> prev -> next = nodeA -> next;
	nodeA -> next -> prev = nodeA -> prev;
	if (pl.head == nodeA) pl.head = nodeA -> next;
	if (pl.tail == nodeA) pl.tail = nodeA -> prev;
	nodeA -> prev = nodeB;
	nodeA -> next = nodeB -> next;
	nodeB -> next -> prev = nodeA;
	nodeB -> next = nodeA;
	if (pl.tail == nodeB) pl.tail = nodeA;
	cout << "Song moved." << endl;
}

void REVERSE_SEGMENT(Playlist &pl, int IdL, int IdR) {
	if (IdL < 1 || IdR > pl.playlistSize || IdL >= IdR) {
		cout << "Invalid range." << endl;
		return;
	}
	Node *current = pl.head;
	for (int i = 1; i < IdL; i++) {
		current = current -> next;
	}
	
	int len = IdR - IdL + 1;
	Node** segment = new Node*[len];
	for (int i = 0; i < len; i++) {
		segment[i] = current;
		current = current -> next;
	}
	int left = 0;
	int right = IdR - IdL; 
	while (left < right) {
	    
	    int tempId = segment[left]->songId;
        segment[left]->songId = segment[right]->songId;
        segment[right]->songId = tempId;
        string tempName = segment[left]->songName;
        segment[left]->songName = segment[right]->songName;
        segment[right]->songName = tempName;
        string tempArtist = segment[left]->artistName;
        segment[left]->artistName = segment[right]->artistName;
        segment[right]->artistName = tempArtist;
        
        int tempDur = segment[left]->duration;
        segment[left]->duration = segment[right]->duration;
        segment[right]->duration = tempDur;
        
        int tempPlay = segment[left]->playCount;
        segment[left]->playCount = segment[right]->playCount;
        segment[right]->playCount = tempPlay;
        
        if (pl.currentSong == segment[left]) pl.currentSong = segment[right];
        else if (pl.currentSong == segment[right]) pl.currentSong = segment[left];
        
        left++;
        right--;
}
    
    delete[] segment;
	cout << "Segment reversed." << endl;
}
void JUMP(Playlist &pl, int IdK) {
	if (IdK < 0) {
		cout << "Invalid jump." << endl;
		return;
	}
	if (!pl.currentSong) return;
	for (int i = 0; i < IdK; i++) {
		pl.currentSong = pl.currentSong->next;
	}
	
	pl.currentSong->playCount++;
    cout << "Playing: " << pl.currentSong->songName << endl;

}
void print(Playlist &pl) {
    cout << "Playlist:";
	if (pl.head) {
		Node *node = pl.head;
		for (int i = 0; i < pl.playlistSize; i++) {
			cout << " " << node-> songName;
			node = node -> next;
		}
	}
	cout << endl;
	if (pl.currentSong) {
		cout << "Current: " << pl.currentSong->songName << endl;
	} else cout << "Current: None" << endl;
	if (!pl.head) return;
}


int main () {
	Playlist pl;
	string command;
	while (getline(cin, command)) {
		stringstream ss(command);
		string cmd;
		ss >> cmd;
		if (cmd == "ADD") {
			int id, dur;
			string name, artist;
			ss >> id >> name >> artist >> dur;
			ADD(pl, id, name, artist, dur);
		}
		else if (cmd == "REMOVE") {
			int id;
			ss >> id;
			REMOVE(pl, id);
		}
		else if (cmd == "PLAY") {
			int id;
			ss >> id;
			PLAY(pl, id);
		}
		else if (cmd == "NEXT") {
			NEXT(pl);
		}
		else if (cmd == "PREV") {
			PREV(pl);
		}
		else if (cmd == "MOVE_AFTER") {
			int ida, idb;
			ss >> ida >> idb;
			MOVE_AFTER(pl, ida, idb);
		}
		else if (cmd == "REVERSE_SEGMENT") {
			int idl, idr;
			ss >> idl >> idr;
			REVERSE_SEGMENT(pl, idl, idr);
		}
		else if (cmd == "JUMP") {
			int idk;
			ss >> idk;
			JUMP(pl, idk);
		}
		else if (cmd == "PRINT") {
			print(pl);
		}
		else if (cmd == "EXIT") {
			cout << "Exiting. Goodbye!" << endl;
			break;
		}
		else {
            cout << "Invalid command." << endl;
        }
}
}
