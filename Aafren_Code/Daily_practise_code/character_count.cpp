#include <iostream>
#include <string>
using namespace std;

int main()
{
    string str = "programming";
    int count[256] = {0};

    // Count character frequency
    for (int i = 0; i < str.length(); i++)
    {
        count[(unsigned char)str[i]]++;
    }

    // Print characters occurring only once
    for (int i = 0; i < str.length(); i++)
    {
        if (count[(unsigned char)str[i]] != 0)
        {
            cout <<str[i]<<"->"<<count[(unsigned char)str[i]]<<endl;
        }
    }

    return 0;
}
