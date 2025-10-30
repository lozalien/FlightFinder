#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <climits>
#include <queue>
#include <sstream>

using namespace std;

class Edge;

class Vertex {
public:
    string code;
    int dvalue;
    Edge* parentedge;
    vector<Edge*> adjlist;
    Vertex(string code) : code(code), dvalue(INT_MAX), parentedge(nullptr) {}
};

class Edge {
public:
    int depttime, arrtime;
    Vertex* origin;
    Vertex* dest;
    string airline, flno;

    Edge(const string& airline, const string& flno, Vertex* origin, Vertex* dest, int depttime, int arrtime)
        : airline(airline), flno(flno), origin(origin), dest(dest), depttime(depttime), arrtime(arrtime) {}
};

class CompareVertices {
public:
    bool operator()(const Vertex* v1, const Vertex* v2) {
        return v1->dvalue > v2->dvalue; // Min-heap based on dvalue
    }
};

class Graph {
public:
    map<string, Vertex*> vmap;
    vector<Edge*> elist;
    priority_queue<Vertex*, vector<Vertex*>, CompareVertices> heap;

    void readAirports(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            exit(EXIT_FAILURE);
        }

        string line;
        getline(file, line);
        while (getline(file, line)) {
            line.erase(0, line.find_first_not_of(" \t\r\n"));
            line.erase(line.find_last_not_of(" \t\r\n") + 1);

            if (line.empty())
                continue;

            Vertex* v = new Vertex(line);
            vmap[line] = v;
        }

        file.close();
    }

    void readFlights(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            exit(EXIT_FAILURE);
        }

        string line;
        getline(file, line);
        while (getline(file, line)) {
            line.erase(0, line.find_first_not_of(" \t\r\n"));
            line.erase(line.find_last_not_of(" \t\r\n") + 1);

            if (line.empty())
                continue;

            istringstream iss(line);
            string airline, flno, originCode, destCode;
            int depttime, arrtime;

            if (!(iss >> airline >> flno >> originCode >> destCode >> depttime >> arrtime)) {
                continue;
            }

            if (vmap.find(originCode) == vmap.end() || vmap.find(destCode) == vmap.end()) {
                continue;
            }

            Vertex* origin = vmap[originCode];
            Vertex* dest = vmap[destCode];
            Edge* e = new Edge(airline, flno, origin, dest, depttime, arrtime);
            elist.push_back(e);
            origin->adjlist.push_back(e);
        }

        file.close();
    }

int dijkstra(const string& srcCode, const string& sinkCode, int starttime) {
    Vertex* src = vmap[srcCode];
    src->dvalue = starttime; // Initialize the source vertex's dvalue to the start time
    heap.push(src); // Add the source vertex to the heap

    while (!heap.empty()) {
        Vertex* u = heap.top();
        heap.pop();

        if (u->code == sinkCode) {
            return u->dvalue; // Found shortest path to destination
        }

        for (Edge* e : u->adjlist) {
            // Check if the flight departure time is later than the arrival time at the connecting airport
            if (e->depttime < u->dvalue) {
                continue; // Skip flights that depart before the current arrival time
            }
            
            int newDeptTime = max(u->dvalue, e->depttime);
            int newArrTime = newDeptTime + (e->arrtime - e->depttime); // Calculate the new arrival time
            if (newArrTime < e->dest->dvalue) {
                e->dest->dvalue = newArrTime;
                e->dest->parentedge = e;
                heap.push(e->dest);
            }
        }
    }

    return -1; // No path found
}


    void printPath(const string& code) {
        Edge* e = vmap[code]->parentedge;
        if (!e) return;
        printPath(e->origin->code);
        cout << e->airline << " " << e->flno << " " << e->origin->code << " " << e->dest->code << " " << e->depttime << " " << e->arrtime << endl;
    }
};

int main(int argc, char* argv[]) {
    if (argc != 4) {
        return EXIT_FAILURE;
    }

    string airportsFile = "airports.txt";
    string flightsFile = "flights.txt";

    Graph graph;
    graph.readAirports(airportsFile);
    graph.readFlights(flightsFile);

    int startTime = stoi(argv[3]);
    int earliestArrivalTime = graph.dijkstra(argv[1], argv[2], startTime);
    cout << earliestArrivalTime << endl;

    //graph.printPath(argv[2]);

    return 0;
}
