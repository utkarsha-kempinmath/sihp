#include <iostream>
#include <vector>
#include <string>
using namespace std;

class ProbabilisticDS
{
    vector<bool> bloom;
    vector<vector<int>> cms;
    int size;

public:
    ProbabilisticDS(int s)
    {
        size = s;
        bloom.resize(size, false);

        cms.resize(3, vector<int>(size, 0));
    }

    int hash1(string s)
    {
        int hash = 0;

        for (char c : s)
        {
            hash += c;
        }

        return hash % size;
    }

    int hash2(string s)
    {
        int hash = 1;

        for (char c : s)
        {
            hash *= c;
        }

        return hash % size;
    }

    void insertBloom(string item)
    {
        bloom[hash1(item)] = true;
        bloom[hash2(item)] = true;

        cout << "Inserted into Bloom Filter\n";
    }

    void searchBloom(string item)
    {
        if (bloom[hash1(item)] &&
            bloom[hash2(item)])
        {
            cout << "Possibly Present\n";
        }
        else
        {
            cout << "Definitely Not Present\n";
        }
    }

    void insertCMS(string item)
    {
        cms[0][hash1(item)]++;
        cms[1][hash2(item)]++;

        cout << "Inserted into Count-Min Sketch\n";
    }

    void frequencyCMS(string item)
    {
        int freq = min(
            cms[0][hash1(item)],
            cms[1][hash2(item)]
        );

        cout << "Estimated Frequency: "
             << freq
             << endl;
    }
};

int main()
{
    ProbabilisticDS p(10);

    int choice;
    string item;

    do
    {
        cout << "\n===== MENU =====";
        cout << "\n1. Insert Bloom";
        cout << "\n2. Search Bloom";
        cout << "\n3. Insert CMS";
        cout << "\n4. Frequency CMS";
        cout << "\n5. Exit";

        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter item: ";
            cin >> item;
            p.insertBloom(item);
            break;

        case 2:
            cout << "Enter item: ";
            cin >> item;
            p.searchBloom(item);
            break;

        case 3:
            cout << "Enter item: ";
            cin >> item;
            p.insertCMS(item);
            break;

        case 4:
            cout << "Enter item: ";
            cin >> item;
            p.frequencyCMS(item);
            break;

        case 5:
            cout << "Exiting...";
            break;
        }

    } while (choice != 5);

    return 0;
}