// slusalice.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <fstream>
#include <bitset>

using namespace std;
class FileViewer
{
public:
    virtual void Display(const char* path)
    {
        ifstream file(path, ios::in);
        if (!file)
        {
            cout << "Не вдалося відкрити файл!\n";
            return;
        }

        char ch;
        while (file.get(ch))
        {
            cout << ch;
        }
        cout << endl;

        file.close();
    }

    virtual ~FileViewer() {}
};
class AsciiFileViewer : public FileViewer
{
public:
    void Display(const char* path) override
    {
        ifstream file(path, ios::in);
        if (!file)
        {
            cout << "Не вдалося відкрити файл!\n";
            return;
        }
        char ch;
        while (file.get(ch))
        {
            cout << (int)(unsigned char)ch << " ";
        }
        cout << endl;
        file.close();
    }
};

class BinaryFileViewer : public FileViewer
{
public:
    void Display(const char* path) override
    {
        ifstream file(path, ios::in | ios::binary);
        if (!file)
        {
            cout << "Не вдалося відкрити файл!\n";
            return;
        }
        unsigned char ch;
        while (file.read((char*)&ch, 1))
        {
            cout << bitset<8>(ch) << " ";
        }
        cout << endl;
        file.close();
    }
};
int main()
{
    const char* filename = "test.txt";
    FileViewer* viewer;
    cout << "=== Звичайний вивід ===\n";
    viewer = new FileViewer();
    viewer->Display(filename);
    delete viewer;
    cout << "\n=== ASCII-коди ===\n";
    viewer = new AsciiFileViewer();
    viewer->Display(filename);
    delete viewer;
    cout << "\n=== Двійковий вигляд ===\n";
    viewer = new BinaryFileViewer();
    viewer->Display(filename);
    delete viewer;
    return 0;
}


// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
