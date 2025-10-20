#include <iostream>
#include <string>
#include "LinkedList.h"

/*
* Author: Rohan Deo ( A01358820 )
*/

using namespace std;

int main()
{
    cout << "Testing LinkedList<int>\n";

    LinkedList<int> list;

    cout << "\nAdd operations\n";
    list.addFirst(10);
    list.print(); 
    list.addLast(20);
    list.print();
    list.addLast(30);
    list.print();
    list.add(1, 15);
    list.print(); 
    list.add(100);
    list.print(); 
    list.addFirst(1); 
    list.print();

    cout << "\nAccessors\n";
    cout << "First Element: " << list.getFirst() << endl;
    cout << "Last Element: " << list.getLast() << endl;
    cout << "Element at index 2: " << list.get(2) << endl;
    cout << "List Size: " << list.getSize() << endl;

    cout << "\nContains / Index\n";
    cout << "Contains 15? " << (list.contains(15) ? "yes" : "no") << endl;
    cout << "Index of 20: " << list.indexOf(20) << endl;
    cout << "Lets add another 20 and see if we get the same index" << endl; 
    list.add(20);
    list.print(); 
    cout << "Last index of 20: " << list.lastIndexOf(20) << endl;
    cout << "Contains 99? " << (list.contains(99) ? "yes" : "no") << endl;

    cout << "\nRemove Operations\n";
    cout << "Removed first: " << list.removeFirst() << endl; 
    cout << "Removed last: " << list.removeLast() << endl;   
    cout << "Removed at index 0: " << list.removeAt(0) << endl; 
    list.add(30); 
    cout << "Added another 30 and now remove all instances of 30, list before:" << endl;
    list.print(); 
    list.remove(30);
    cout << "List now:" << endl; 
    list.print();

    // remove non-existing
    list.remove(404); // should not crash

    cout << "\nSet Operation\n";
    list.addLast(40);
    list.addLast(50);
    list.print();
    int old = list.set(1, 45);
    cout << "Replaced " << old << " with 45\n";
    list.print();

    cout << "\nIterator Traversal\n";
    for(Iterator<int> it = list.begin(); it != list.end(); ++it) cout << *it << endl;
    cout << endl;

    cout << "\nCopy Constructor\n";
    LinkedList<int> copy(list);
    cout << "Original: ";
    list.print();
    cout << "Copy: ";
    copy.print();
    cout << "Lets add to Original to see if Copy changes: " << endl; 
    list.add(500);
    cout << "Original: ";
    list.print();
    cout << "Copy: ";
    copy.print();

    cout << "\nClear\n";
    list.clear();
    cout << "List cleared. Is empty? " << (list.isEmpty() ? "yes" : "no") << endl;

    cout << "\nEdge cases \n";
    try 
    {
        cout << "Trying getFirst on empty list: " << list.getFirst() << endl;
    }
    catch(exception& e) 
    {
        cout << "Caught exception: " << e.what() << endl;
    }

    try
    {
        cout << "Trying getLast on empty list: " << list.getLast() << endl;
    }
    catch (exception& e)
    {
        cout << "Caught exception: " << e.what() << endl;
    }

    try
    {
        cout << "Trying removeFirst on empty list: " << list.removeFirst() << endl;
    }
    catch (exception& e)
    {
        cout << "Caught exception: " << e.what() << endl;
    }

    try
    {
        cout << "Trying removeLast on empty list: " << list.removeLast() << endl;
    }
    catch (exception& e)
    {
        cout << "Caught exception: " << e.what() << endl;
    }

    try
    {
        cout << "Trying removeAt on empty list: " << list.removeAt(0) << endl;
    }
    catch (exception& e)
    {
        cout << "Caught exception: " << e.what() << endl;
    }

    try
    {
        cout << "Trying set on empty list: " << list.set(0 , 44) << endl;
    }
    catch (exception& e)
    {
        cout << "Caught exception: " << e.what() << endl;
    }

    try
    {
        cout << "Trying get on empty list: " << list.get(0) << endl;
    }
    catch (exception& e)
    {
        cout << "Caught exception: " << e.what() << endl;
    }

    cout << "\nTesting LinkedList<string>\n";
    LinkedList<string> words;
    words.addFirst("world");
    words.addFirst("hello");
    words.addLast("!");
    words.print();

    cout << "Contains 'hello'? " << (words.contains("hello") ? "yes" : "no") << endl;
    cout << "Index of '!': " << words.indexOf("!") << endl;

    return 0;
}
