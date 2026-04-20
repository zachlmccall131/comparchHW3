#include <iostream>
#include <fstream>
#include <vector>
#include <queue>

using namespace std;

struct CacheLine {
    bool valid;
    int tag;

    CacheLine() {
        valid = false;
        tag = -1;
    }
};

int main(int argc, char* argv[]) {
    if (argc != 4) {
        cout << "Usage: ./cache_sim num_entries associativity input_file\n";
        return 1;
    }

    int num_entries = stoi(argv[1]);
    int associativity = stoi(argv[2]);
    string input_file = argv[3];

    int num_sets = num_entries / associativity;

    // Create cache
    vector<vector<CacheLine> > cache(num_sets,
        vector<CacheLine>(associativity));

    // FIFO tracking per set
    vector<queue<int> > fifo(num_sets);

    ifstream infile(input_file);
    ofstream outfile("cache_sim_output");

    int address;

    while (infile >> address) {
        int set_index = address % num_sets;
        int tag = address / num_sets;

        bool hit = false;

        // Check for hit
        for (int i = 0; i < associativity; i++) {
            if (cache[set_index][i].valid &&
                cache[set_index][i].tag == tag) {
                hit = true;
                break;
            }
        }

        if (hit) {
            outfile << address << " : HIT\n";
        } else {
            outfile << address << " : MISS\n";

            bool placed = false;

            // Try empty slot first
            for (int i = 0; i < associativity; i++) {
                if (!cache[set_index][i].valid) {
                    cache[set_index][i].valid = true;
                    cache[set_index][i].tag = tag;
                    fifo[set_index].push(i);
                    placed = true;
                    break;
                }
            }

            // If full, replace oldest (FIFO)
            if (!placed) {
                int replace_index = fifo[set_index].front();
                fifo[set_index].pop();

                cache[set_index][replace_index].tag = tag;

                fifo[set_index].push(replace_index);
            }
        }
    }

    infile.close();
    outfile.close();

    return 0;
}