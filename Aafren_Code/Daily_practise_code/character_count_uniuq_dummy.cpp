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
    cout<<endl;
    // Print duplicate characters occurring only once
    cout<<"Duplicate characters in string:";
    for (int i = 0; i < str.length(); i++)
    {
        if (count[(unsigned char)str[i]] == 1)
        {
            cout << str[i];
        }
    }
     cout<<endl;

    // Print Unique characters occurring only once
    cout<<"Unique characters in string:";
    for (int i = 0; i < str.length(); i++)
    {
        if (count[(unsigned char)str[i]] > 1)
        {
            cout << str[i];
        }
    }
     cout<<endl;

    //print count each characters
    cout<<"count of each characters in string:"<<endl;
    for (int i = 0; i < str.length(); i++)
    {
        if (count[(unsigned char)str[i]] != 0)
        {
            cout <<str[i]<<"->"<<count[(unsigned char)str[i]]<<endl;
        }
    }
    
    return 0;
}
