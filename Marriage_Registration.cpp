#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#define MAX 100
using namespace std;
using ll = long long;
ll que[MAX];
ll first = -1;
ll last = -1;
ll plus18 = 0;
void enque(ll value)
{
    if (last == MAX - 1)
    {
        cout << "Queue overflow!" << endl;
        return;
    }
    if (first == -1)
    {
        first = 0;
    }
    que[++last] = value;
}
void ins(ll pos, ll value)
{
    if (last == MAX - 1)
    {
        cout << "Queue overflow!" << endl;
        return;
    }
    for (ll i = last + 1; i > pos; i--)
    {
        que[i] = que[i - 1];
    }
    que[pos] = value;
    last++;
}
ll deque(ll pos)
{
    if (first == -1 || pos < first || pos > last)
    {
        cout << "Invalid position." << endl;
        return -1;
    }
    ll removed = que[pos];
    for (ll i = pos; i < last; i++)
    {
        que[i] = que[i + 1];
    }
    last--;
    if (last < first)
    {
        first = last = -1;
    }
    return removed;
}
void showqu()
{
    if (first == -1)
    {
        cout << "Queue is empty." << endl;
        return;
    }
    cout << "Queue: ";
    for (ll i = first; i <= last; i++)
    {
        cout << que[i] << " ";
    }
    cout << endl;
}
void bubsort()
{
    for (ll i = first; i < last; i++)
    {
        for (ll j = first; j < last - (i - first); j++)
        {
            if (que[j] > que[j + 1])
            {
                ll temp = que[j];
                que[j] = que[j + 1];
                que[j + 1] = temp;
            }
        }
    }
    cout << "Queue sorted using bubble sort." << endl;
}
ll binsort(ll value)
{
    ll low = first;
    ll high = last;
    while (low <= high)
    {
        ll mid = (low + high) / 2;
        if (que[mid] == value)
        {
            return mid;
        }
        else if (que[mid] < value)
        {
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }
    return -1;
}
void compute(const string &pat, ll M, vector<ll> &lps)
{
    ll len = 0;
    ll i = 1;
    lps[0] = 0;
    while (i < M)
    {
        if (pat[i] == pat[len])
        {
            lps[i++] = ++len;
        }
        else
        {
            if (len != 0)
            {
                len = lps[len - 1];
            }
            else
            {
                lps[i++] = 0;
            }
        }
    }
}
bool kmp(const string &pattern, const string &text)
{
    ll M = pattern.size();
    ll N = text.size();
    if (M != N)
    {
        return false;
    }
    if (M == 0)
    {
        return true;
    }
    vector<ll> lps(M);
    compute(pattern, M, lps);
    ll i = 0;
    ll j = 0;
    while (i < N)
    {
        if (pattern[j] == text[i])
        {
            j++;
            i++;
        }
        else
        {
            if (j != 0)
            {
                j = lps[j - 1];
            }
            else
            {
                i++;
            }
        }
    }
    return j == M;
}
struct Node
{
    string name;
    Node *next;
};
Node *LL = nullptr;
void createLL(ll n)
{
    Node *temp;
    Node *newNode;
    for (ll i = 0; i < n; i++)
    {
        newNode = new Node;
        cout << "Enter name " << i + 1 << ": ";
        cin >> newNode->name;
        newNode->next = nullptr;
        if (LL == nullptr)
        {
            LL = newNode;
        }
        else
        {
            temp = LL;
            while (temp->next != nullptr)
            {
                temp = temp->next;
            }
            temp->next = newNode;
        }
    }
}
void printLL()
{
    Node *temp = LL;
    if (temp == nullptr)
    {
        cout << "\033[1;31mLinked list is empty.\033[0m";
        return;
    }
    cout << "Linked List: ";
    while (temp != nullptr)
    {
        cout << temp->name;
        if (temp->next != nullptr)
        {
            cout << " -> ";
        }
        temp = temp->next;
    }
    cout << endl;
}
void deleteLL()
{
    Node *temp;
    while (LL != nullptr)
    {
        temp = LL;
        LL = LL->next;
        delete temp;
    }
}
void saveData(const string &id)
{
    ofstream file("marriage_data.txt");
    if (!file)
    {
        cout << "Unable to open data file." << endl;
        return;
    }
    file << id << endl;
    file << last - first + 1 << endl;
    if (first != -1)
    {
        for (ll i = first; i <= last; i++)
        {
            file << que[i] << " ";
        }
    }
    file << endl;
    file << plus18 << endl;
    Node *temp = LL;
    while (temp != nullptr)
    {
        file << temp->name << endl;
        temp = temp->next;
    }
    file.close();
}
void loadData(string &id)
{
    ifstream file("marriage_data.txt");
    if (!file)
    {
        return;
    }
    file >> id;
    ll n;
    file >> n;
    first = -1;
    last = -1;
    for (ll i = 0; i < n; i++)
    {
        ll age;
        file >> age;
        enque(age);
    }
    file >> plus18;
    string name;
    while (file >> name)
    {
        Node *newNode = new Node;
        newNode->name = name;
        newNode->next = nullptr;
        if (LL == nullptr)
        {
            LL = newNode;
        }
        else
        {
            Node *temp = LL;
            while (temp->next != nullptr)
            {
                temp = temp->next;
            }
            temp->next = newNode;
        }
    }
    file.close();
}
int main()
{
    string id, inputID;
    ll choice;
    loadData(id);
    while (true)
    {
        cout << "\nMenu:\n";
        cout << "1. Input ID\n";
        cout << "2. Input Ages\n";
        cout << "3. Edit\n";
        cout << "4. Initiate Sort\n";
        cout << "5. Put Condition\n";
        cout << "6. Linked List Name\n";
        cout << "7. Print Linked List\n";
        cout << "8. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        switch (choice)
        {
            case 1:
            {
                cout << "Enter your ID: ";
                cin >> id;
                saveData(id);
                break;
            }
            case 2:
            {
                ll n, age;
                cout << "How many ages to input? ";
                cin >> n;
                for (ll i = 0; i < n; i++)
                {
                    cout << "Enter age " << i + 1 << ": ";
                    cin >> age;
                    enque(age);
                }
                saveData(id);
                break;
            }
            case 3:
            {
                cout << "Re-enter your ID: ";
                cin >> inputID;
                if (!kmp(id, inputID))
                {
                    cout << "\033[1;31mWrong person!\033[0m\n";
                    break;
                }
                ll pos, newAge;
                cout << "Enter position to delete and insert new value (1-based index): ";
                cin >> pos;
                pos--;
                if (pos < first || pos > last)
                {
                    cout << "\033[1;31mInvalid position.\033[0m\n";
                    break;
                }
                deque(pos);
                cout << "Enter new age to insert at position " << pos + 1 << ": ";
                cin >> newAge;
                ins(pos, newAge);
                showqu();
                saveData(id);
                break;
            }
            case 4:
            {
                bubsort();
                showqu();
                saveData(id);
                break;
            }
            case 5:
            {
                ll subchoice;
                do
                {
                    cout << "\nCondition Menu:\n";
                    cout << "1. Remove below 18\n";
                    cout << "2. Show above 18\n";
                    cout << "3. Exit condition\n";
                    cout << "Enter choice: ";
                    cin >> subchoice;
                    if (subchoice == 1)
                    {
                        if (first == -1)
                        {
                            cout << "\033[1;31mNo data found\033[0m\n";
                            break;
                        }
                        bubsort();
                        plus18 = 0;
                        for (ll i = first; i <= last;)
                        {
                            if (que[i] < 18)
                            {
                                deque(i);
                            }
                            else
                            {
                                i++;
                            }
                        }
                        for (ll i = first; i <= last; i++)
                        {
                            if (que[i] >= 18)
                            {
                                plus18++;
                            }
                        }
                        cout << "Removed all below 18." << endl;
                        showqu();
                        saveData(id);
                    }
                    else if (subchoice == 2)
                    {
                        if (first == -1)
                        {
                            cout << "\033[1;31mNo data found\033[0m\n";
                            break;
                        }
                        cout << "People above 18 (Total: " << plus18 << "):\n";
                        for (ll i = first; i <= last; i++)
                        {
                            if (que[i] >= 18)
                            {
                                cout << que[i] << " (Ready for marriage)\n";
                            }
                        }
                    }
                } while (subchoice != 3);
                break;
            }
            case 6:
            {
                cout << "Creating Linked List with " << plus18 << " nodes (people above 18)...\n";
                createLL(plus18);
                saveData(id);
                break;
            }
            case 7:
            {
                printLL();
                break;
            }
            case 8:
            {
                saveData(id);
                deleteLL();
                cout << "\nExiting program.\n" << endl;
                return 0;
            }
            default:
            {
                cout << "Invalid choice." << endl;
            }
        }
    }
    return 0;
}