#include <iostream>
#include <vector>
#include <string>
using namespace std;

class CityNavigation
{
private:
    vector<string> cityName;
    vector<vector<int>> roads;


    void dfs(int node, vector<bool> &visited)
    {
        visited[node] = true;
        cout << cityName[node] << " ";

        for (int i = 0; i < roads[node].size(); i++)
        {
            int next = roads[node][i];

            if (visited[next] == false)
            {
                dfs(next, visited);
            }
        }
    }


    bool dfsPath(int current, int destination, vector<bool> &visited, vector<int> &path)
    {
        visited[current] = true;
        path.push_back(current);

        if (current == destination)
        {
            return true;
        }

        for (int i = 0; i < roads[current].size(); i++)
        {
            int next = roads[current][i];

            if (visited[next] == false)
            {
                if (dfsPath(next, destination, visited, path))
                {
                    return true;
                }
            }
        }

        path.pop_back();   // backtracking
        return false;
    }

public:
   
    CityNavigation()
    {
        cityName.push_back("Delhi");
        cityName.push_back("Mumbai");
        cityName.push_back("Jaipur");
        cityName.push_back("Chennai");
        cityName.push_back("Kolkata");
        cityName.push_back("Hyderabad");

        roads.resize(6);

       
        roads[0].push_back(1);
        roads[0].push_back(2);

        roads[1].push_back(0);
        roads[1].push_back(3);
        roads[1].push_back(5);

        roads[2].push_back(0);

        roads[3].push_back(1);
        roads[3].push_back(4);

        roads[4].push_back(3);
        roads[4].push_back(5);

        roads[5].push_back(1);
        roads[5].push_back(4);
    }

    // feature 1
    void showMap()
    {
        cout << "\nCity Map:\n";

        for (int i = 0; i < cityName.size(); i++)
        {
            cout << i << " " << cityName[i] << " -> ";

            for (int j = 0; j < roads[i].size(); j++)
            {
                cout << cityName[roads[i][j]] << " ";
            }

            cout << endl;
        }
    }

    // feature 2
    void traversal(int start)
    {
        vector<bool> visited(6, false);

        cout << "\nDFS Traversal: ";
        dfs(start, visited);
        cout << endl;
    }

    // feature 3
    void findPath(int source, int destination)
    {
        vector<bool> visited(6, false);
        vector<int> path;

        bool found = dfsPath(source, destination, visited, path);

        if (found)
        {
            cout << "\nPath Found: ";

            for (int i = 0; i < path.size(); i++)
            {
                cout << cityName[path[i]];

                if (i != path.size() - 1)
                {
                    cout << " -> ";
                }
            }

            cout << "\nTotal Stops: " << path.size() << endl;
        }
        else
        {
            cout << "\nNo path found\n";
        }
    }

    // feature 4
    void directRoadCheck(int c1, int c2)
    {
        bool found = false;

        for (int i = 0; i < roads[c1].size(); i++)
        {
            if (roads[c1][i] == c2)
            {
                found = true;
                break;
            }
        }

        if (found)
        {
            cout << "\nDirect Road: YES\n";
        }
        else
        {
            cout << "\nDirect Road: NO\n";
        }
    }

    // feature 5
    void checkConnected()
    {
        vector<bool> visited(6, false);

        dfs(0, visited);

        bool connected = true;

        for (int i = 0; i < 6; i++)
        {
            if (visited[i] == false)
            {
                connected = false;
                break;
            }
        }

        if (connected)
        {
            cout << "\nGraph is Connected\n";
        }
        else
        {
            cout << "\nGraph is Not Connected\n";
        }
    }

    // feature 6
    void menu()
    {
        int choice;

        do
        {
            cout << "\n========================";
            cout << "\nCITY NAVIGATION SYSTEM";
            cout << "\n========================";
            cout << "\n1. Show City Map";
            cout << "\n2. DFS Traversal";
            cout << "\n3. Find Path";
            cout << "\n4. Check Direct Road";
            cout << "\n5. Check Graph Connected";
            cout << "\n0. Exit";
            cout << "\nEnter choice: ";
            cin >> choice;

            int a, b;

            switch (choice)
            {
            case 1:
                showMap();
                break;

            case 2:
                cout << "Enter start city index: ";
                cin >> a;
                traversal(a);
                break;

            case 3:
                cout << "Enter source city: ";
                cin >> a;
                cout << "Enter destination city: ";
                cin >> b;
                findPath(a, b);
                break;

            case 4:
                cout << "Enter first city: ";
                cin >> a;
                cout << "Enter second city: ";
                cin >> b;
                directRoadCheck(a, b);
                break;

            case 5:
                checkConnected();
                break;

            case 0:
                cout << "Program ended";
                break;

            default:
                cout << "Invalid choice";
            }

        } while (choice != 0);
    }
};

int main()
{
    CityNavigation obj;
    obj.menu();

    return 0;
}