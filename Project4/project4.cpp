#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <climits>

using namespace std;

int main() {
    string label;
    int num_frames;
    
    // Read "Frames" and the number of frames
    if (cin >> label >> num_frames) {
        // Valid input start
    } else {
        return 0;
    }

    vector<int> pages;
    int page;
    while (cin >> page) {
        pages.push_back(page);
    }

    // Print the reference string
    for (size_t i = 0; i < pages.size(); ++i) {
        cout << pages[i] << (i == pages.size() - 1 ? "" : " ");
    }
    cout << endl;

    cout << "Page replacement using LRU" << endl;

    vector<int> frames; // Stores the pages currently in frames
    vector<int> last_used; // Stores the time step when the frame was last used
    int page_faults = 0;

    for (int t = 0; t < pages.size(); ++t) {
        int current_page = pages[t];
        bool found = false;
        int found_index = -1;

        // Check if page is already in a frame
        for (int i = 0; i < frames.size(); ++i) {
            if (frames[i] == current_page) {
                found = true;
                found_index = i;
                break;
            }
        }

        if (found) {
            // Page hit
            last_used[found_index] = t;
        } else {
            // Page fault
            page_faults++;
            if (frames.size() < num_frames) {
                // Still have empty frames
                frames.push_back(current_page);
                last_used.push_back(t);
            } else {
                // Need to replace
                int lru_index = -1;
                int min_time = INT_MAX;
                for (int i = 0; i < frames.size(); ++i) {
                    if (last_used[i] < min_time) {
                        min_time = last_used[i];
                        lru_index = i;
                    }
                }
                
                if (lru_index != -1) {
                    frames[lru_index] = current_page;
                    last_used[lru_index] = t;
                }
            }
        }

        // Print current state
        cout << "time step " << t << ":";
        for (int i = 0; i < frames.size(); ++i) {
            cout << " " << frames[i];
        }
        cout << endl;
    }

    cout << "total number of page faults = " << page_faults << endl;

    return 0;
}

/*
The program uses the LRU page replacement algorithm. It starts by reading how many frames we have and 
the sequence of page references. I keep two vectors in parallel: one for the pages currently loaded 
and another for when each page was last used. As I loop through the reference string, 
I check if the page is already in a frame. If it’s a hit, I just update its timestamp. 
If it’s a miss, I either put it into an empty frame or, if everything’s full, find the page 
with the oldest timestamp and replace it. At each step, the program prints 
the current frame state, and at the end, it reports the total number of page faults.
*/
