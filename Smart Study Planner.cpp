#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <sstream>
#include <limits>
#include <algorithm>
using namespace std;

struct Topic {
    string name;
    double hours;   
    double marks;  
    double ratio;  
};


double readPositive(const string& message) {
    double value;
    while (true) {
        cout << message;
        if (cin >> value && value > 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  Please enter a number bigger than 0.\n";
    }
}

int main() {
   

    int n = (int)readPositive("Number of topics: ");
    vector<Topic> topics(n);

    for (int i = 0; i < n; i++) {
        cout << "\nTopic " << i + 1 << "\n";
        cout << "  Name: ";
        getline(cin, topics[i].name);              
        topics[i].marks = readPositive("  Marks: ");
        topics[i].ratio = topics[i].marks / topics[i].hours;   // step 1
    }

    double totalHours = readPositive("\nTotal study hours available: ");
    double remaining = totalHours;

   
    sort(topics.begin(), topics.end(), [](const Topic& a, const Topic& b) {
        return a.ratio > b.ratio;
        });

    cout << fixed << setprecision(1);
    cout << "\n--- Your study plan ---\n";
    cout << std::left << setw(20) << "Topic" << setw(13) << "Marks/hour"
        << setw(19) << "Hours to study" << "Marks gained\n";
    cout << string(62, '-') << "\n";

    double totalMarks = 0;
    for (int i = 0; i < n && remaining > 0; i++) {
        double take = min(topics[i].hours, remaining);
        double gain = take * topics[i].ratio;

        string hoursText = to_string((int)take);
        if (take != (int)take) {
            ostringstream tmp;
            tmp << fixed << setprecision(1) << take;
            hoursText = tmp.str();
        }
        if (take < topics[i].hours) hoursText += " (partial)";

        cout << std::left << setw(20) << topics[i].name
            << setw(13) << topics[i].ratio
            << setw(19) << hoursText
            << gain << "\n";

        totalMarks += gain;
        remaining -= take;
    }

    cout << string(62, '-') << "\n";
    cout << "Hours used : " << (totalHours - remaining) << " of " << totalHours << "\n";
    cout << "Total marks: " << totalMarks << "\n";
    return 0;
}