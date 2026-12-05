#include <iostream>
#include <cassert>
#include <stdexcept>
#include "ArrayBasedDeque.hpp" 
#include "ArrayBasedMinHeap.hpp" 
#include <type_traits>
#include "ArrayBasedPriorityQueue.hpp" 
#include "ArrayBasedQueue.hpp" 
#include "arrayBasedStack.hpp" 
#include "BinarySearchTree.hpp" 
#include "BinaryTree.hpp" 
#include <string>
#include <utility> 
#include "ChainingHashTable.hpp"  
#include "CircularList.hpp" 
#include "Graph.hpp" 
#include "HandMadeVector.hpp"  
#include "LinkedList.hpp"  
#include "LinkedListBasedDeque.hpp" 
#include "LinkedListBasedPriorityQueue.hpp" 
#include "LinkedListBasedQueue.hpp" 
#include "LinkedListBasedStack.hpp" 
#include <optional> 
#include "OpenAddressingHashTable.hpp"


// testing functions sepereated for each data type 
void testOpenAddressingHashTable() {
    // 1. Test empty table state and missing keys across all probe types
    OpenAddressingHashTable<int, std::string> linearTable(5, ProbeType::LINEAR);
    assert(linearTable.empty());
    assert(linearTable.size() == 0);
    assert(!linearTable.find(100).has_value());
    assert(!linearTable.remove(100));

    // 2. Test insert, update existing key, find, and remove (LINEAR probing)
    linearTable.insert(1, "one");
    linearTable.insert(2, "two");
    linearTable.insert(3, "three");
    assert(!linearTable.empty());
    assert(linearTable.size() == 3);
    assert(linearTable.find(2).has_value() && *linearTable.find(2) == "two");

    // Update existing key value without increasing size
    linearTable.insert(2, "TWO_UPDATED");
    assert(linearTable.size() == 3);
    assert(*linearTable.find(2) == "TWO_UPDATED");

    // Remove existing key (tombstone handling) and verify lookup stability
    assert(linearTable.remove(2));
    assert(!linearTable.remove(2));
    assert(linearTable.size() == 2);
    assert(!linearTable.find(2).has_value());
    assert(linearTable.find(3).has_value() && *linearTable.find(3) == "three");

    // Re-insert after deletion
    linearTable.insert(2, "two_again");
    assert(linearTable.size() == 3);
    assert(*linearTable.find(2) == "two_again");

    // 3. Test automatic rehash when load factor exceeds 0.75
    OpenAddressingHashTable<int, int> growTable(3, ProbeType::LINEAR);
    for (int i = 0; i < 20; ++i) {
        growTable.insert(i, i * 10);
    }
    assert(growTable.size() == 20);
    for (int i = 0; i < 20; ++i) {
        auto found = growTable.find(i);
        assert(found.has_value());
        assert(*found == i * 10);
    }

    // 4. Test QUADRATIC probing with collisions and deletions
    OpenAddressingHashTable<int, std::string> quadTable(7, ProbeType::QUADRATIC);
    for (int k = 1; k <= 12; ++k) {
        // Keys spaced by 7 force collisions on a prime-sized table
        quadTable.insert(k * 7, "val_" + std::to_string(k));
    }
    assert(quadTable.size() == 12);
    assert(quadTable.remove(21));
    assert(!quadTable.find(21).has_value());
    assert(*quadTable.find(28) == "val_4");
    quadTable.insert(21, "val_3_reinserted");
    assert(*quadTable.find(21) == "val_3_reinserted");

    // 5. Test DOUBLE hashing probing and manual rehash()
    OpenAddressingHashTable<int, std::string> doubleTable(7, ProbeType::DOUBLE);
    for (int k = 1; k <= 10; ++k) {
        doubleTable.insert(k * 7, "dbl_" + std::to_string(k));
    }
    assert(doubleTable.size() == 10);
    doubleTable.rehash();
    assert(doubleTable.size() == 10);
    for (int k = 1; k <= 10; ++k) {
        auto found = doubleTable.find(k * 7);
        assert(found.has_value());
        assert(*found == "dbl_" + std::to_string(k));
    }

    std::cout << "test Open Addressing HashTable passed" << std::endl;
}
void testLinkedListBasedStack() {
    // 1. Test empty stack behavior
    LinkedListBasedStack<int> stack;
    assert(stack.isEmpty());
    assert(stack.peek() == 0);
    assert(stack.pop() == 0);
    assert(stack.isEmpty());

    // 2. Test push and peek (LIFO order)
    stack.push(10);
    assert(!stack.isEmpty());
    assert(stack.peek() == 10);

    stack.push(20);
    stack.push(30);
    assert(stack.peek() == 30);

    // 3. Test pop until empty, then reuse
    assert(stack.pop() == 30);
    assert(stack.peek() == 20);
    assert(stack.pop() == 20);
    assert(stack.peek() == 10);
    assert(stack.pop() == 10);
    assert(stack.isEmpty());

    stack.push(40);
    stack.push(50);
    assert(!stack.isEmpty());
    assert(stack.peek() == 50);

    // 4. Test copy constructor, copy assignment, self-assignment, and independence
    LinkedListBasedStack<int> copiedStack(stack);
    assert(!copiedStack.isEmpty());
    assert(copiedStack.peek() == 50);

    copiedStack.push(99);
    assert(stack.pop() == 50);
    assert(stack.pop() == 40);
    assert(stack.isEmpty());

    // Original stack popping does not affect the copied stack
    assert(copiedStack.pop() == 99);
    assert(copiedStack.pop() == 50);
    assert(copiedStack.pop() == 40);
    assert(copiedStack.isEmpty());

    LinkedListBasedStack<int> assignedStack;
    assignedStack.push(777);
    assignedStack = copiedStack; // Assign an empty stack over a non-empty one
    assert(assignedStack.isEmpty());

    copiedStack.push(11);
    copiedStack.push(22);
    assignedStack = copiedStack;
    assert(!assignedStack.isEmpty());
    assert(assignedStack.peek() == 22);

    // Self-assignment
    assignedStack = assignedStack;
    assert(assignedStack.peek() == 22);
    assert(assignedStack.pop() == 22);
    assert(assignedStack.pop() == 11);
    assert(assignedStack.isEmpty());

    // 5. Test clear() and reuse
    assignedStack.push(100);
    assignedStack.push(200);
    assignedStack.clear();
    assert(assignedStack.isEmpty());
    assert(assignedStack.peek() == 0);

    assignedStack.push(300);
    assert(!assignedStack.isEmpty());
    assert(assignedStack.peek() == 300);
    assert(assignedStack.pop() == 300);
    assert(assignedStack.isEmpty());

    std::cout << "Linked List Based Stack test Passed" << std::endl;
}
void testLinkedListBasedQueue() {
    // 1. اختبار الطابور الفارغ والاستثناءات
    LinkedListBasedQueue<int> q;
    assert(q.isEmpty());

    bool threwPeek = false;
    try {
        (void)q.peek();
    }
    catch (const std::runtime_error&) {
        threwPeek = true;
    }
    assert(threwPeek);

    bool threwDequeue = false;
    try {
        (void)q.dequeue();
    }
    catch (const std::runtime_error&) {
        threwDequeue = true;
    }
    assert(threwDequeue);

    // 2. اختبار enqueue و peek (ترتيب الدخول أولاً يخرج أولاً)
    q.enqueue(10);
    assert(!q.isEmpty());
    assert(q.peek() == 10);

    q.enqueue(20);
    q.enqueue(30);
    assert(q.peek() == 10); // المقدمة تبقى 10 حتى يتم إخراجها

    // 3. اختبار dequeue حتى التفريغ الكامل ثم إعادة الاستخدام
    assert(q.dequeue() == 10);
    assert(q.peek() == 20);
    assert(q.dequeue() == 20);
    assert(q.peek() == 30);
    assert(q.dequeue() == 30);
    assert(q.isEmpty());

    // بعد التفريغ الكامل، يجب أن يعيد enqueue ضبط البداية والنهاية دون مشاكل
    q.enqueue(40);
    q.enqueue(50);
    assert(!q.isEmpty());
    assert(q.peek() == 40);
    assert(q.dequeue() == 40);
    assert(q.dequeue() == 50);
    assert(q.isEmpty());

    // 4. اختبار Copy Constructor و Copy Assignment والإسناد الذاتي والاستقلال
    q.enqueue(1);
    q.enqueue(2);
    q.enqueue(3);

    LinkedListBasedQueue<int> copiedQ(q);
    assert(!copiedQ.isEmpty());
    assert(copiedQ.peek() == 1);

    copiedQ.enqueue(99);
    assert(q.dequeue() == 1);
    assert(q.dequeue() == 2);
    assert(q.dequeue() == 3);
    assert(q.isEmpty());

    // النسخة المنسوخة لم تتأثر بإفراغ الأصل
    assert(copiedQ.dequeue() == 1);
    assert(copiedQ.dequeue() == 2);
    assert(copiedQ.dequeue() == 3);
    assert(copiedQ.dequeue() == 99);
    assert(copiedQ.isEmpty());

    LinkedListBasedQueue<int> assignedQ;
    assignedQ.enqueue(777);
    assignedQ = copiedQ; // إسناد طابور فارغ فوق طابور غير فارغ
    assert(assignedQ.isEmpty());

    copiedQ.enqueue(11);
    copiedQ.enqueue(22);
    assignedQ = copiedQ;
    assert(!assignedQ.isEmpty());
    assert(assignedQ.peek() == 11);

    // إسناد ذاتي
    assignedQ = assignedQ;
    assert(assignedQ.peek() == 11);
    assert(assignedQ.dequeue() == 11);
    assert(assignedQ.dequeue() == 22);
    assert(assignedQ.isEmpty());

    std::cout <<  "LinkedList Based Queue test passed" << std::endl;
}
void testLinkedListBasedPriorityQueue() {
    // 1. اختبار الصف الفارغ والاستثناءات
    LinkedListBasedPriorityQueue<int> pq;
    assert(pq.isEmpty());
    assert(pq.getSize() == 0);
    assert(pq.head == nullptr);

    bool threwPeek = false;
    try {
        (void)pq.peek();
    }
    catch (const std::runtime_error&) {
        threwPeek = true;
    }
    assert(threwPeek);

    bool threwDequeue = false;
    try {
        (void)pq.dequeue();
    }
    catch (const std::runtime_error&) {
        threwDequeue = true;
    }
    assert(threwDequeue);

    // 2. اختبار enqueue وترتيب الأولوية (القيمة الأصغر أولاً)
    pq.enqueue(30);
    assert(!pq.isEmpty());
    assert(pq.getSize() == 1);
    assert(pq.peek() == 30);

    pq.enqueue(10); // أولوية أعلى من 30 -> يصبح في المقدمة
    assert(pq.getSize() == 2);
    assert(pq.peek() == 10);

    pq.enqueue(50); // أولوية أقل من 30 -> يذهب للخلف
    assert(pq.getSize() == 3);
    assert(pq.peek() == 10);

    pq.enqueue(20); // يقع بين 10 و 30
    assert(pq.getSize() == 4);
    assert(pq.peek() == 10);

    // 3. اختبار إخراج العناصر بالترتيب الصحيح حتى التفريغ
    assert(pq.dequeue() == 10);
    assert(pq.getSize() == 3);
    assert(pq.peek() == 20);

    assert(pq.dequeue() == 20);
    assert(pq.dequeue() == 30);
    assert(pq.dequeue() == 50);
    assert(pq.isEmpty());
    assert(pq.getSize() == 0);
    assert(pq.head == nullptr);

    // 4. اختبار النسخ العميق والإسناد الذاتي واستقلال النسخ
    pq.enqueue(40);
    pq.enqueue(5);
    pq.enqueue(15);

    LinkedListBasedPriorityQueue<int> copiedPq(pq);
    assert(copiedPq.getSize() == 3);
    assert(copiedPq.peek() == 5);

    copiedPq.enqueue(1);
    assert(pq.peek() == 5); // الأصل لم يتأثر

    LinkedListBasedPriorityQueue<int> assignedPq;
    assignedPq.enqueue(100);
    assignedPq = copiedPq;
    assert(assignedPq.getSize() == copiedPq.getSize());
    assert(assignedPq.peek() == 1);

    // إسناد ذاتي
    assignedPq = assignedPq;
    assert(assignedPq.getSize() == copiedPq.getSize());
    assert(assignedPq.peek() == 1);

    // 5. اختبار clear وإعادة الاستخدام
    assignedPq.clear();
    assert(assignedPq.isEmpty());
    assert(assignedPq.getSize() == 0);
    assert(assignedPq.head == nullptr);

    assignedPq.enqueue(88);
    assert(assignedPq.getSize() == 1);
    assert(assignedPq.peek() == 88);

    std::cout << "LinkedListBasedPriorityQueue test passed " << std::endl;
}
void testLinkedListBasedDeque() {
    // 1. Empty deque state and exception checks
    LinkedListBasedDeque<int> dq;
    assert(dq.isEmpty());
    assert(dq.head == nullptr);
    assert(dq.tail == nullptr);

    bool threwFront = false;
    try {
        (void)dq.peekFront();
    }
    catch (const std::runtime_error&) {
        threwFront = true;
    }
    assert(threwFront);

    bool threwBack = false;
    try {
        (void)dq.peekBack();
    }
    catch (const std::runtime_error&) {
        threwBack = true;
    }
    assert(threwBack);

    bool threwPopFront = false;
    try {
        (void)dq.popFront();
    }
    catch (const std::runtime_error&) {
        threwPopFront = true;
    }
    assert(threwPopFront);

    bool threwPopBack = false;
    try {
        (void)dq.popBack();
    }
    catch (const std::runtime_error&) {
        threwPopBack = true;
    }
    assert(threwPopBack);

    // 2. pushFront, pushBack, peekFront, peekBack
    dq.pushFront(20); // [20]
    assert(!dq.isEmpty());
    assert(dq.head == dq.tail);
    assert(dq.peekFront() == 20);
    assert(dq.peekBack() == 20);

    dq.pushFront(10); // [10, 20]
    assert(dq.peekFront() == 10);
    assert(dq.peekBack() == 20);

    dq.pushBack(30);  // [10, 20, 30]
    dq.pushBack(40);  // [10, 20, 30, 40]
    assert(dq.peekFront() == 10);
    assert(dq.peekBack() == 40);

    // 3. popFront and popBack down to empty
    assert(dq.popFront() == 10); // [20, 30, 40]
    assert(dq.peekFront() == 20);

    assert(dq.popBack() == 40);  // [20, 30]
    assert(dq.peekBack() == 30);

    assert(dq.popBack() == 30);  // [20]
    assert(dq.head == dq.tail);
    assert(dq.peekFront() == 20);
    assert(dq.peekBack() == 20);

    assert(dq.popFront() == 20); // []
    assert(dq.isEmpty());
    assert(dq.head == nullptr);
    assert(dq.tail == nullptr);

    // 4. Copy constructor, copy assignment, self-assignment, and independence
    dq.pushBack(1);
    dq.pushBack(2);
    dq.pushBack(3); // [1, 2, 3]

    LinkedListBasedDeque<int> copiedDq(dq);
    assert(!copiedDq.isEmpty());
    assert(copiedDq.peekFront() == 1);
    assert(copiedDq.peekBack() == 3);

    copiedDq.pushBack(99);
    assert(dq.peekBack() == 3); // original unaffected

    LinkedListBasedDeque<int> assignedDq;
    assignedDq.pushBack(500);
    assignedDq = copiedDq;
    assert(assignedDq.peekFront() == 1);
    assert(assignedDq.peekBack() == 99);

    // Self-assignment
    assignedDq = assignedDq;
    assert(assignedDq.peekFront() == 1);
    assert(assignedDq.peekBack() == 99);

    // 5. clear() and reuse
    assignedDq.clear();
    assert(assignedDq.isEmpty());
    assert(assignedDq.head == nullptr);
    assert(assignedDq.tail == nullptr);

    assignedDq.pushFront(77);
    assert(!assignedDq.isEmpty());
    assert(assignedDq.head == assignedDq.tail);
    assert(assignedDq.peekFront() == 77);
    assert(assignedDq.peekBack() == 77);

    std::cout << "LinkedListBasedDeque tests passed!" << std::endl;
}
void testLinkedList() {
    // 1. التحقق من حذف النسخ ودعم النقل
    static_assert(!std::is_copy_constructible<LinkedList<int>>::value,
        "Copy constructor should be deleted");
    static_assert(!std::is_copy_assignable<LinkedList<int>>::value,
        "Copy assignment should be deleted");
    static_assert(std::is_move_constructible<LinkedList<int>>::value,
        "Move constructor should be available");
    static_assert(std::is_move_assignable<LinkedList<int>>::value,
        "Move assignment should be available");

    // 2. اختبار القائمة الفارغة والعمليات الآمنة عليها
    LinkedList<int> list;
    assert(list.head == nullptr);
    assert(list.tail == nullptr);
    assert(list.countNodes() == 0);
    assert(list.findNode(10) == nullptr);
    assert(list.begin() == list.end());

    list.deleteNode(10);
    assert(list.countNodes() == 0);

    LinkedList<int>::Iterator endAfterErase = list.erase(list.end());
    assert(endAfterErase == list.end());
    list.printList();

    // 3. اختبار add و pushFront و pushBack (lvalue و rvalue) و back()
    list.add(20);
    assert(list.head != nullptr && list.tail != nullptr);
    assert(list.head == list.tail);
    assert(list.countNodes() == 1);
    assert(list.back() == 20);

    list.pushFront(10);
    assert(list.head->data == 10);
    assert(list.tail->data == 20);
    assert(list.countNodes() == 2);

    int val30 = 30;
    list.pushBack(val30);
    assert(list.back() == 30);
    assert(list.countNodes() == 3);

    list.deleteNode(40);
    list.pushBack(40);
    assert(list.back() == 40);
    assert(list.countNodes() == 4);

    list.printList();

    // 4. اختبار findNode والـ Iterator (القراءة والتعديل والتكرار الثابت const)
    assert(list.findNode(20) != nullptr);
    assert(list.findNode(999) == nullptr);

    int sum = 0;
    for (auto it = list.begin(); it != list.end(); ++it) {
        sum += *it;
    }
    assert(sum == 100);

    for (auto it = list.begin(); it != list.end(); ++it) {
        if (*it == 20) {
            *it = 25;
            break;
        }
    }
    assert(list.findNode(25) != nullptr);
    assert(list.findNode(20) == nullptr);

    const LinkedList<int>& constList = list;
    int constCount = 0;
    for (auto it = constList.begin(); it != constList.end(); ++it) {
        ++constCount;
    }
    assert(constCount == 4);
    assert(constList.back() == 40);

    // 5. اختبار erase(Iterator) من البداية، الوسط، والنهاية
    auto it = list.begin();
    it = list.erase(it);
    assert(it != list.end() && *it == 25);
    assert(list.head->data == 25);
    assert(list.countNodes() == 3);

    for (auto cur = list.begin(); cur != list.end(); ++cur) {
        if (*cur == 30) {
            auto nextIt = list.erase(cur);
            assert(nextIt != list.end() && *nextIt == 40);
            break;
        }
    }
    assert(list.countNodes() == 2);
    assert(list.findNode(30) == nullptr);

    for (auto cur = list.begin(); cur != list.end(); ++cur) {
        if (*cur == 40) {
            auto nextIt = list.erase(cur);
            assert(nextIt == list.end());
            break;
        }
    }
    assert(list.countNodes() == 1);
    assert(list.head != nullptr && list.tail != nullptr);
    assert(list.head == list.tail);
    assert(list.back() == 25);

    list.erase(list.begin());
    assert(list.head == nullptr);
    assert(list.tail == nullptr);
    assert(list.countNodes() == 0);

    // 6. اختبار deleteNode (رأس، وسط، ذيل، عنصر وحيد)
    list.add(1);
    list.add(2);
    list.add(3);
    list.add(4);

    list.deleteNode(1);
    assert(list.head->data == 2 && list.countNodes() == 3);

    list.deleteNode(3);
    assert(list.findNode(3) == nullptr && list.countNodes() == 2);

    list.deleteNode(4);
    assert(list.tail != nullptr && list.tail->data == 2 && list.countNodes() == 1);

    list.deleteNode(2);
    assert(list.head == nullptr && list.tail == nullptr && list.countNodes() == 0);

    // 7. اختبار Move Constructor و Move Assignment والنقل الذاتي
    list.add(50);
    list.add(60);
    list.add(70);

    LinkedList<int> movedList(std::move(list));
    assert(movedList.countNodes() == 3);
    assert(movedList.head->data == 50);
    assert(movedList.back() == 70);
    assert(list.head == nullptr);
    assert(list.tail == nullptr);
    assert(list.countNodes() == 0);

    LinkedList<int> moveAssignedList;
    moveAssignedList.add(999);
    moveAssignedList = std::move(movedList);
    assert(moveAssignedList.countNodes() == 3);
    assert(moveAssignedList.findNode(999) == nullptr);
    assert(moveAssignedList.head->data == 50);
    assert(moveAssignedList.back() == 70);
    assert(movedList.head == nullptr);
    assert(movedList.tail == nullptr);
    assert(movedList.countNodes() == 0);

    moveAssignedList = std::move(moveAssignedList);
    assert(moveAssignedList.countNodes() == 3);
    assert(moveAssignedList.head->data == 50);
    assert(moveAssignedList.back() == 70);

    // 8. اختبار clear() وإعادة الاستخدام بعدها
    moveAssignedList.clear();
    assert(moveAssignedList.head == nullptr);
    assert(moveAssignedList.tail == nullptr);
    assert(moveAssignedList.countNodes() == 0);

    moveAssignedList.pushFront(123);
    assert(moveAssignedList.countNodes() == 1);
    assert(moveAssignedList.head == moveAssignedList.tail);
    assert(moveAssignedList.back() == 123);

    std::cout << "LinkedList tests passed!" << std::endl;
}
void testHandMadeVector() {
    // 1. اختبار الحالة الابتدائية
    HandMadeVector<int> vec;
    assert(vec.getSize() == 0);
    assert(vec.getCapacity() == 2);

    // 2. اختبار pushBack وتوسيع السعة تلقائياً
    vec.pushBack(10);
    vec.pushBack(20);
    assert(vec.getSize() == 2);
    assert(vec.getCapacity() == 2);
    assert(vec[0] == 10);
    assert(vec[1] == 20);

    vec.pushBack(30); // يتجاوز السعة الأولية (2) -> تتضاعف إلى 4
    assert(vec.getSize() == 3);
    assert(vec.getCapacity() >= 3);
    assert(vec[0] == 10);
    assert(vec[1] == 20);
    assert(vec[2] == 30);

    // 3. اختبار pushFront وتعديل العناصر عبر []
    vec.pushFront(5); // [5, 10, 20, 30]
    assert(vec.getSize() == 4);
    assert(vec[0] == 5);
    assert(vec[1] == 10);
    assert(vec[2] == 20);
    assert(vec[3] == 30);

    vec[1] = 15;
    assert(vec[1] == 15);

    // 4. اختبار Copy Constructor و Copy Assignment والنسخ الذاتي
    HandMadeVector<int> copiedVec(vec);
    assert(copiedVec.getSize() == vec.getSize());
    for (int i = 0; i < vec.getSize(); ++i) {
        assert(copiedVec[i] == vec[i]);
    }

    copiedVec[0] = 99;
    assert(vec[0] == 5); // التأكد من استقلال النسخة

    HandMadeVector<int> assignedVec;
    assignedVec.pushBack(1);
    assignedVec = vec;
    assert(assignedVec.getSize() == vec.getSize());
    for (int i = 0; i < vec.getSize(); ++i) {
        assert(assignedVec[i] == vec[i]);
    }

    // نسخ ذاتي
    assignedVec = assignedVec;
    assert(assignedVec.getSize() == vec.getSize());
    assert(assignedVec[0] == 5);

    std::cout << "HandMadeVector tests passed!" << std::endl;
}
void testGraph() {
    // 1. اختبار صحة عدد الرؤوس عند البناء (صفر أو سالب يرمي invalid_argument)
    bool threwInvalidVertices = false;
    try {
        Graph invalidGraph(0);
    }
    catch (const std::invalid_argument&) {
        threwInvalidVertices = true;
    }
    assert(threwInvalidVertices);

    bool threwNegativeVertices = false;
    try {
        Graph negGraph(-3, true);
    }
    catch (const std::invalid_argument&) {
        threwNegativeVertices = true;
    }
    assert(threwNegativeVertices);

    // 2. اختبار رسم غير موجه (Undirected)
    Graph ug(4);
    assert(ug.vertexCount() == 4);
    assert(!ug.isDirected());
    assert(ug.neighbors(0).empty());

    ug.addEdge(0, 1, 5);
    ug.addEdge(0, 2, 12);
    ug.addEdge(1, 3, 7);

    assert(ug.hasEdge(0, 1));
    assert(ug.hasEdge(1, 0));
    assert(ug.hasEdge(0, 2));
    assert(ug.hasEdge(2, 0));
    assert(!ug.hasEdge(0, 3));

    int w = -1;
    assert(ug.getWeight(0, 1, w) && w == 5);
    assert(ug.getWeight(1, 0, w) && w == 5);
    assert(ug.getWeight(0, 2, w) && w == 12);
    assert(!ug.getWeight(0, 3, w));
    assert(ug.neighbors(0).size() == 2);

    // حافة ذاتية في رسم غير موجه (تُضاف مرة واحدة فقط)
    ug.addEdge(2, 2, 9);
    assert(ug.hasEdge(2, 2));
    assert(ug.getWeight(2, 2, w) && w == 9);
    assert(ug.neighbors(2).size() == 2); // 0 و 2

    // 3. اختبار إزالة الحواف في الرسم غير الموجه
    assert(ug.removeEdge(0, 1));
    assert(!ug.hasEdge(0, 1));
    assert(!ug.hasEdge(1, 0));
    assert(!ug.removeEdge(0, 1)); // إزالة مكررة ترجع false

    assert(ug.removeEdge(2, 2));
    assert(!ug.hasEdge(2, 2));

    // 4. اختبار رسم موجه (Directed)
    Graph dg(3, true);
    assert(dg.vertexCount() == 3);
    assert(dg.isDirected());

    dg.addEdge(0, 1, 4);
    dg.addEdge(1, 2); // وزن افتراضي = 1

    assert(dg.hasEdge(0, 1));
    assert(!dg.hasEdge(1, 0)); // اتجاه واحد فقط
    assert(dg.getWeight(0, 1, w) && w == 4);
    assert(dg.getWeight(1, 2, w) && w == 1);
    assert(!dg.getWeight(1, 0, w));

    assert(!dg.removeEdge(1, 0));
    assert(dg.removeEdge(0, 1));
    assert(!dg.hasEdge(0, 1));

    // 5. اختبار النسخ (Copy Constructor و Copy Assignment) والاستقلالية
    Graph copiedDg(dg);
    assert(copiedDg.vertexCount() == dg.vertexCount());
    assert(copiedDg.isDirected() == dg.isDirected());
    assert(copiedDg.hasEdge(1, 2));

    copiedDg.addEdge(2, 0, 8);
    assert(copiedDg.hasEdge(2, 0));
    assert(!dg.hasEdge(2, 0));

    Graph assignedDg(2, true);
    assignedDg = copiedDg;
    assert(assignedDg.vertexCount() == 3);
    assert(assignedDg.hasEdge(2, 0));

    // نسخ ذاتي
    assignedDg = assignedDg;
    assert(assignedDg.vertexCount() == 3);
    assert(assignedDg.hasEdge(2, 0));

    // 6. اختبار الفهارس خارج الحدود (out_of_range)
    bool threwOutOfRange = false;
    try {
        ug.hasEdge(-1, 0);
    }
    catch (const std::out_of_range&) {
        threwOutOfRange = true;
    }
    assert(threwOutOfRange);

    bool threwUpperOutOfRange = false;
    try {
        dg.addEdge(0, 3, 2);
    }
    catch (const std::out_of_range&) {
        threwUpperOutOfRange = true;
    }
    assert(threwUpperOutOfRange);

    bool threwNeighborsOutOfRange = false;
    try {
        (void)dg.neighbors(5);
    }
    catch (const std::out_of_range&) {
        threwNeighborsOutOfRange = true;
    }
    assert(threwNeighborsOutOfRange);

    std::cout << "Graph tests passed!" << std::endl;
}
void testCircularList() {
    // 1. التحقق من أن النسخ محذوف كما هو محدد في الكلاس
    static_assert(!std::is_copy_constructible<CircularList<int>>::value,
        "Copy constructor should be deleted");
    static_assert(!std::is_copy_assignable<CircularList<int>>::value,
        "Copy assignment should be deleted");

    // 2. اختبار القائمة الفارغة والعمليات الآمنة عليها
    CircularList<int> list;
    assert(list.head == nullptr);
    assert(list.tail == nullptr);
    assert(list.findNode(10) == nullptr);

    list.popFront();
    list.popBack();
    list.deleteAt(0);
    list.deleteAt(1);
    list.printList();

    // 3. اختبار pushBack و pushFront والروابط الدائرية
    list.pushBack(20); // [20]
    assert(list.head != nullptr && list.tail != nullptr);
    assert(list.head == list.tail);
    assert(list.head->data == 20);
    assert(list.head->next == list.head);
    assert(list.head->prev == list.head);

    list.pushFront(10); // [10, 20]
    assert(list.head->data == 10);
    assert(list.tail->data == 20);
    assert(list.head->next == list.tail);
    assert(list.head->prev == list.tail);
    assert(list.tail->next == list.head);
    assert(list.tail->prev == list.head);

    list.pushBack(30); // [10, 20, 30]
    assert(list.head->data == 10);
    assert(list.tail->data == 30);

    // 4. اختبار findNode (موجود وغير موجود)
    Node2<int>* found20 = list.findNode(20);
    assert(found20 != nullptr && found20->data == 20);
    assert(found20->prev->data == 10);
    assert(found20->next->data == 30);
    assert(list.findNode(999) == nullptr);

    // 5. اختبار pushAt (بداية، وسط، نهاية، وموضع أكبر من الطول)
    list.pushAt(5, 1);   // [5, 10, 20, 30]
    assert(list.head->data == 5);

    list.pushAt(15, 3);  // [5, 10, 15, 20, 30]
    Node2<int>* found15 = list.findNode(15);
    assert(found15 != nullptr);
    assert(found15->prev->data == 10);
    assert(found15->next->data == 20);

    list.pushAt(40, 100); // يتجاوز الطول -> يضاف في النهاية: [5, 10, 15, 20, 30, 40]
    assert(list.tail->data == 40);
    assert(list.tail->next == list.head);
    assert(list.head->prev == list.tail);

    list.printList();

    // 6. اختبار deleteAt (موضع غير صالح، بداية، وسط، نهاية، وموضع يتجاوز الطول)
    list.deleteAt(0);    // غير صالح -> لا تغيير
    list.deleteAt(50);   // يتجاوز الطول -> لا تغيير
    assert(list.head->data == 5);
    assert(list.tail->data == 40);

    list.deleteAt(1);    // حذف 5 -> [10, 15, 20, 30, 40]
    assert(list.head->data == 10);
    assert(list.head->prev == list.tail);

    list.deleteAt(2);    // حذف 15 -> [10, 20, 30, 40]
    assert(list.findNode(15) == nullptr);
    assert(list.head->next->data == 20);
    assert(list.head->next->prev == list.head);

    // حذف عنصر الذيل عبر deleteAt عندما يكون في موضع الذيل (الموضع 4)
    list.deleteAt(4);    // حذف 40 -> [10, 20, 30]
    assert(list.tail->data == 30);
    assert(list.tail->next == list.head);
    assert(list.head->prev == list.tail);

    // 7. اختبار popFront و popBack حتى الوصول إلى عنصر واحد ثم التفريغ الكامل
    list.popFront();     // حذف 10 -> [20, 30]
    assert(list.head->data == 20);
    assert(list.tail->data == 30);

    list.popBack();      // حذف 30 -> [20]
    assert(list.head == list.tail);
    assert(list.head->data == 20);
    assert(list.head->next == list.head);
    assert(list.head->prev == list.head);

    list.popBack();      // حذف 20 -> فارغة
    assert(list.head == nullptr);
    assert(list.tail == nullptr);

    // 8. اختبار clear() وإعادة الاستخدام بعدها
    list.pushBack(100);
    list.pushBack(200);
    list.pushBack(300);
    assert(list.head != nullptr && list.tail != nullptr);

    list.clear();
    assert(list.head == nullptr);
    assert(list.tail == nullptr);
    assert(list.findNode(100) == nullptr);

    list.pushFront(77);
    assert(list.head != nullptr && list.head == list.tail);
    assert(list.head->data == 77);
    assert(list.head->next == list.head);
    assert(list.head->prev == list.head);

    std::cout << "CircularList tests passed!" << std::endl;
}
void testChainingHashTable() {
    // 1. التحقق من أن النسخ محذوف وأن النقل متاح
    static_assert(!std::is_copy_constructible<ChainingHashTable<std::string, int>>::value,
        "Copy constructor should be deleted");
    static_assert(!std::is_copy_assignable<ChainingHashTable<std::string, int>>::value,
        "Copy assignment should be deleted");
    static_assert(std::is_move_constructible<ChainingHashTable<std::string, int>>::value,
        "Move constructor should be available");
    static_assert(std::is_move_assignable<ChainingHashTable<std::string, int>>::value,
        "Move assignment should be available");

    // 2. اختبار الجدول الفارغ والسعة الصفرية/السالبة
    ChainingHashTable<std::string, int> ht(4);
    assert(ht.empty());
    assert(ht.size() == 0);
    assert(!ht.contains("missing"));

    int outVal = -1;
    assert(!ht.get("missing", outVal));
    assert(outVal == -1);
    assert(!ht.remove("missing"));

    ChainingHashTable<int, int> tinyHt(0);
    assert(tinyHt.empty());
    tinyHt.insert(1, 100);
    assert(tinyHt.size() == 1);
    assert(tinyHt.contains(1));

    // 3. اختبار insert و get و contains وتحديث قيمة مفتاح موجود
    ht.insert("apple", 10);
    ht.insert(std::string("banana"), 20);
    assert(!ht.empty());
    assert(ht.size() == 2);
    assert(ht.contains("apple"));
    assert(ht.contains("banana"));

    assert(ht.get("apple", outVal) && outVal == 10);
    assert(ht.get("banana", outVal) && outVal == 20);

    ht.insert("apple", 15);
    assert(ht.size() == 2);
    assert(ht.get("apple", outVal) && outVal == 15);

    // 4. اختبار operator[] للقراءة، الإدراج التلقائي، والتعديل
    ht["cherry"] = 30;
    assert(ht.size() == 3);
    assert(ht.contains("cherry"));
    assert(ht["cherry"] == 30);

    ht["cherry"] = 35;
    assert(ht.size() == 3);
    assert(ht["cherry"] == 35);

    // 5. اختبار reserve و rehash مع تجاوز معامل التحميل 0.75
    ht.reserve(16);
    for (int i = 0; i < 12; ++i) {
        ht.insert("key_" + std::to_string(i), i * 10);
    }
    assert(ht.size() == 15);
    for (int i = 0; i < 12; ++i) {
        assert(ht.get("key_" + std::to_string(i), outVal) && outVal == i * 10);
    }

    // 6. اختبار remove وحذف عنصر غير موجود
    assert(ht.remove("banana"));
    assert(!ht.contains("banana"));
    assert(!ht.get("banana", outVal));
    assert(ht.size() == 14);
    assert(!ht.remove("banana"));

    // 7. اختبار Move Constructor و Move Assignment والنقل الذاتي
    std::size_t expectedSize = ht.size();
    ChainingHashTable<std::string, int> movedHt(std::move(ht));
    assert(movedHt.size() == expectedSize);
    assert(movedHt.get("apple", outVal) && outVal == 15);
    assert(ht.empty());
    assert(ht.size() == 0);

    ChainingHashTable<std::string, int> moveAssignedHt;
    moveAssignedHt["old_key"] = 999;
    moveAssignedHt = std::move(movedHt);
    assert(moveAssignedHt.size() == expectedSize);
    assert(!moveAssignedHt.contains("old_key"));
    assert(moveAssignedHt.get("key_3", outVal) && outVal == 30);
    assert(movedHt.empty());

    // نقل ذاتي
    moveAssignedHt = std::move(moveAssignedHt);
    assert(moveAssignedHt.size() == expectedSize);
    assert(moveAssignedHt.get("key_3", outVal) && outVal == 30);

    // 8. اختبار clear() وإعادة الاستخدام بعدها
    moveAssignedHt.clear();
    assert(moveAssignedHt.empty());
    assert(moveAssignedHt.size() == 0);
    assert(!moveAssignedHt.contains("key_3"));

    moveAssignedHt.insert("after_clear", 42);
    assert(moveAssignedHt.size() == 1);
    assert(moveAssignedHt.get("after_clear", outVal) && outVal == 42);

    std::cout << "ChainingHashTable tests passed!" << std::endl;
}
void testBinaryTree() {
    // 1. اختبار الشجرة الفارغة
    BinaryTree<int> tree;
    assert(tree.getRoot() == nullptr);
    assert(tree.countNodes() == 0);
    assert(!tree.search(10));

    tree.preOrderTraversal(tree.getRoot());
    tree.inOrderTraversal(tree.getRoot());
    tree.outOrderTraversal(tree.getRoot());
    tree.postOrderTraversal(tree.getRoot());
    tree.dfsTraversal(tree.getRoot());
    tree.bfsTraversal(tree.getRoot());
    std::cout << "stage 1" << std::endl;
    // 2. اختبار الإدراج بالعرض (Level-order) والبحث وحساب العقد
    tree.insert(1);
    tree.insert(2);
    tree.insert(3);
    tree.insert(4);
    tree.insert(5);
    tree.insert(6);

    assert(tree.getRoot() != nullptr);
    assert(tree.getRoot()->data == 1);
    assert(tree.countNodes() == 6);
    assert(tree.search(1));
    assert(tree.search(4));
    assert(tree.search(6));
    assert(!tree.search(99));
    std::cout << "stage 2" << std::endl;

    // طباعة مختلف طرق العبور للتحقق من عملها دون أخطاء
    std::cout << "PreOrder: ";
    tree.preOrderTraversal(tree.getRoot());
    std::cout << "END" << std::endl;

    std::cout << "InOrder: ";
    tree.inOrderTraversal(tree.getRoot());
    std::cout << "END" << std::endl;

    std::cout << "OutOrder: ";
    tree.outOrderTraversal(tree.getRoot());
    std::cout << "END" << std::endl;

    std::cout << "PostOrder: ";
    tree.postOrderTraversal(tree.getRoot());
    std::cout << "END" << std::endl;

    std::cout << "DFS: ";
    tree.dfsTraversal(tree.getRoot());
    std::cout << "END" << std::endl;

    std::cout << "BFS: ";
    tree.bfsTraversal(tree.getRoot());
    std::cout << "END" << std::endl;
    std::cout << "stage 3" << std::endl;

    // 3. اختبار Copy Constructor و Copy Assignment والنسخ الذاتي
    BinaryTree<int> copiedTree(tree);
    assert(copiedTree.getRoot() != nullptr);
    assert(copiedTree.getRoot() != tree.getRoot());
    assert(copiedTree.countNodes() == 6);
    assert(copiedTree.search(5));

    BinaryTree<int> assignedTree;
    assignedTree.insert(100);
    assignedTree = tree;
    assert(assignedTree.getRoot() != nullptr);
    assert(assignedTree.getRoot() != tree.getRoot());
    assert(assignedTree.countNodes() == 6);
    assert(assignedTree.search(6));

    std::cout << "stage 4" << std::endl;

    // نسخ ذاتي
    assignedTree = assignedTree;
    assert(assignedTree.countNodes() == 6);
    assert(assignedTree.search(6));
    std::cout << "stage 5" << std::endl;

    // تعديل النسخة والتأكد من عدم تأثر الشجرة الأصلية
    copiedTree.insert(7);
    assert(copiedTree.countNodes() == 7);
    assert(copiedTree.search(7));
    assert(tree.countNodes() == 6);
    assert(!tree.search(7));
    std::cout << "stage 6" << std::endl;


    std::cout << "BinaryTree tests passed!" << std::endl;
}
void testBinarySearchTree() {
    // 1. اختبار الشجرة الفارغة
    BinarySearchTree<int> bst;
    assert(bst.getRoot() == nullptr);
    assert(bst.minValue(bst.getRoot()) == nullptr);
    assert(bst.maxDepth(bst.getRoot()) == 0);
    assert(bst.minDepth(bst.getRoot()) == 0);
    assert(!bst.hasPathSum(bst.getRoot(), 0));
    assert(bst.deleteNode(bst.getRoot(), 10) == nullptr);

    // 2. اختبار الإدراج ورفض القيم المكررة
    bst.insert(50);
    bst.insert(30);
    bst.insert(70);
    bst.insert(20);
    bst.insert(40);
    bst.insert(60);
    bst.insert(80);

    assert(bst.getRoot() != nullptr);
    assert(bst.getRoot()->data == 50);
    assert(bst.minValue(bst.getRoot())->data == 20);
    assert(bst.maxDepth(bst.getRoot()) == 3);
    assert(bst.minDepth(bst.getRoot()) == 3);

    // المسارات: 50 -> 30 -> 20 = 100 ، و 50 -> 30 -> 40 = 120
    assert(bst.hasPathSum(bst.getRoot(), 100));
    assert(bst.hasPathSum(bst.getRoot(), 120));
    assert(!bst.hasPathSum(bst.getRoot(), 999));

    // اختبار LCA (أدنى سلف مشترك)
    TreeNode<int>* node20 = bst.getRoot()->left->left;
    TreeNode<int>* node40 = bst.getRoot()->left->right;
    TreeNode<int>* lca20_40 = bst.findLCA(bst.getRoot(), node20, node40);
    assert(lca20_40 != nullptr && lca20_40->data == 30);

    TreeNode<int>* node60 = bst.getRoot()->right->left;
    TreeNode<int>* lca20_60 = bst.findLCA(bst.getRoot(), node20, node60);
    assert(lca20_60 != nullptr && lca20_60->data == 50);

    // منع القيم المكررة
    bool threwDuplicate = false;
    try {
        bst.insert(40);
    }
    catch (const std::runtime_error&) {
        threwDuplicate = true;
    }
    assert(threwDuplicate);

    // طباعة العبور والستويات للتأكد من عملها دون أخطاء
    bst.preOrderTraversal(bst.getRoot());
    std::cout << "END" << std::endl;
    bst.inOrderTraversal(bst.getRoot());
    std::cout << "END" << std::endl;
    bst.outOrderTraversal(bst.getRoot());
    std::cout << "END" << std::endl;
    bst.postOrderTraversal(bst.getRoot());
    std::cout << "END" << std::endl;
    bst.printLevels(bst.getRoot());

    // 3. اختبار Copy Constructor و Copy Assignment والنسخ الذاتي
    BinarySearchTree<int> copiedTree(bst);
    assert(copiedTree.getRoot() != nullptr);
    assert(copiedTree.getRoot() != bst.getRoot());
    assert(copiedTree.getRoot()->data == 50);
    assert(copiedTree.maxDepth(copiedTree.getRoot()) == 3);

    BinarySearchTree<int> assignedTree;
    assignedTree.insert(100);
    assignedTree = bst;
    assert(assignedTree.getRoot() != nullptr);
    assert(assignedTree.getRoot() != bst.getRoot());
    assert(assignedTree.getRoot()->data == 50);

    // نسخ ذاتي
    assignedTree = assignedTree;
    assert(assignedTree.getRoot() != nullptr);
    assert(assignedTree.getRoot()->data == 50);

    // 4. اختبار الحذف من شجرة مستقلة (ورقة، طفل واحد، طفلان)
    BinarySearchTree<int> delTree;
    delTree.insert(20);
    delTree.insert(10);
    delTree.insert(30);
    delTree.insert(25);
    delTree.insert(35);

    // حذف عقدة ورقة (25)
    TreeNode<int>* r = delTree.getRoot();
    r = delTree.deleteNode(r, 25);
    assert(r->right->left == nullptr);

    // حذف عقدة بطفل واحد (30 له ابن أيمن 35 بعد حذف 25)
    r = delTree.deleteNode(r, 30);
    assert(r->right->data == 35);

    // حذف عقدة بطفلين (10 أو 20): نختبر حذف 20 عبر شجرة صغيرة بطفلين (10 و 30)
    BinarySearchTree<int> twoChildTree;
    twoChildTree.insert(20);
    twoChildTree.insert(10);
    twoChildTree.insert(30);
    TreeNode<int>* newRoot = twoChildTree.deleteNode(twoChildTree.getRoot(), 20);
    assert(newRoot != nullptr);
    assert(newRoot->data == 30);
    assert(newRoot->left != nullptr && newRoot->left->data == 10);

    // تنظيف العقد المتبقية في twoChildTree قبل تدميرها كي لا يحاول ~BinarySearchTree حذف عقد محذوفة
    newRoot = twoChildTree.deleteNode(newRoot, 10);
    newRoot = twoChildTree.deleteNode(newRoot, 30);
    assert(newRoot == nullptr);

    std::cout << "BinarySearchTree tests passed!" << std::endl;
}
void testArrayBasedStack() {
    // 1. اختبار الحجم غير الصالح والسلوك عند المكدس الفارغ
    bool threwInvalidSize = false;
    try {
        arrayBasedStack<int> badStack(0);
    }
    catch (const std::invalid_argument&) {
        threwInvalidSize = true;
    }
    assert(threwInvalidSize);

    arrayBasedStack<int> st(3);
    assert(st.isEmpty());
    assert(!st.isFull());
    assert(st.peek() == int());
    assert(st.pop() == int());
    assert(st.isEmpty());

    // 2. اختبار الإضافة (LIFO) والامتلاء
    st.push(10);
    st.push(20);
    st.push(30);
    assert(!st.isEmpty());
    assert(st.isFull());
    assert(st.peek() == 30);

    // تجاوز السعة لا يغير القمة ولا يسبب انهياراً
    st.push(40);
    assert(st.isFull());
    assert(st.peek() == 30);

    // 3. اختبار Copy Constructor و Copy Assignment والنسخ الذاتي
    arrayBasedStack<int> copiedStack(st);
    assert(copiedStack.isFull());
    assert(copiedStack.peek() == 30);

    arrayBasedStack<int> assignedStack(2);
    assignedStack.push(99);
    assignedStack = st;
    assert(assignedStack.isFull());
    assert(assignedStack.peek() == 30);

    // نسخ ذاتي
    assignedStack = assignedStack;
    assert(assignedStack.isFull());
    assert(assignedStack.peek() == 30);

    // تعديل النسخة والتأكد من عدم تأثر المكدس الأصلي
    assert(copiedStack.pop() == 30);
    assert(copiedStack.peek() == 20);
    assert(!copiedStack.isFull());
    assert(st.isFull());
    assert(st.peek() == 30);

    // 4. اختبار الإخراج بالكامل وإعادة الاستخدام بعد التفريغ
    assert(st.pop() == 30);
    assert(st.pop() == 20);
    assert(st.pop() == 10);
    assert(st.isEmpty());
    assert(!st.isFull());

    st.push(55);
    assert(!st.isEmpty());
    assert(st.peek() == 55);
    assert(st.pop() == 55);
    assert(st.isEmpty());

    std::cout << "arrayBasedStack tests passed!" << std::endl;
}
void testArrayBasedQueue() {
    // 1. اختبار السعة غير الصالحة والاستثناءات عند الفراغ
    bool threwInvalidCap = false;
    try {
        ArrayBasedQueue<int> badQueue(0);
    }
    catch (const std::invalid_argument&) {
        threwInvalidCap = true;
    }
    assert(threwInvalidCap);

    ArrayBasedQueue<int> q(3);
    assert(q.isEmpty());
    assert(!q.isFull());

    bool threwEmptyDequeue = false;
    try {
        q.dequeue();
    }
    catch (const std::runtime_error&) {
        threwEmptyDequeue = true;
    }
    assert(threwEmptyDequeue);

    bool threwEmptyPeek = false;
    try {
        q.peek();
    }
    catch (const std::runtime_error&) {
        threwEmptyPeek = true;
    }
    assert(threwEmptyPeek);

    // 2. اختبار السلوك الدائري (wrap-around) عبر enqueue و dequeue
    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);
    assert(q.isFull());
    assert(!q.isEmpty());
    assert(q.peek() == 10);

    bool threwFullEnqueue = false;
    try {
        q.enqueue(40);
    }
    catch (const std::overflow_error&) {
        threwFullEnqueue = true;
    }
    assert(threwFullEnqueue);

    assert(q.dequeue() == 10);
    assert(q.dequeue() == 20);
    assert(!q.isFull());
    assert(!q.isEmpty());
    assert(q.peek() == 30);

    // التفاف المؤشرات حول نهاية المصفوفة الدائرية
    q.enqueue(40);
    q.enqueue(50);
    assert(q.isFull());
    assert(q.peek() == 30);

    // 3. اختبار Copy Constructor و Copy Assignment والنسخ الذاتي أثناء التفاف المؤشرات
    ArrayBasedQueue<int> copiedQueue(q);
    assert(copiedQueue.isFull());
    assert(copiedQueue.peek() == 30);

    ArrayBasedQueue<int> assignedQueue(2);
    assignedQueue.enqueue(99);
    assignedQueue = q;
    assert(assignedQueue.isFull());
    assert(assignedQueue.peek() == 30);

    // نسخ ذاتي
    assignedQueue = assignedQueue;
    assert(assignedQueue.isFull());
    assert(assignedQueue.peek() == 30);

    // تعديل النسخة والتأكد من عدم تأثر الأصل
    assert(copiedQueue.dequeue() == 30);
    assert(copiedQueue.peek() == 40);
    assert(!copiedQueue.isFull());
    assert(q.isFull());
    assert(q.peek() == 30);

    // 4. اختبار إفراغ الطابور بالكامل وإعادة استخدامه بعد التفريغ
    assert(q.dequeue() == 30);
    assert(q.dequeue() == 40);
    assert(q.dequeue() == 50);
    assert(q.isEmpty());
    assert(!q.isFull());

    q.enqueue(77);
    assert(!q.isEmpty());
    assert(q.peek() == 77);
    assert(q.dequeue() == 77);
    assert(q.isEmpty());

    std::cout << "ArrayBasedQueue tests passed!" << std::endl;
}
void testArrayBasedPriorityQueue() {
    // 1. التحقق من أن النسخ محذوف كما هو محدد في الكلاس
    static_assert(!std::is_copy_constructible<ArrayBasedPriorityQueue<int>>::value,
        "Copy constructor should be deleted");
    static_assert(!std::is_copy_assignable<ArrayBasedPriorityQueue<int>>::value,
        "Copy assignment should be deleted");

    // 2. اختبار السعة غير الصالحة والاستثناءات عند الفراغ
    bool threwInvalidCap = false;
    try {
        ArrayBasedPriorityQueue<int> badPq(0);
    }
    catch (const std::invalid_argument&) {
        threwInvalidCap = true;
    }
    assert(threwInvalidCap);

    ArrayBasedPriorityQueue<int> pq(4);
    assert(pq.isEmpty());
    assert(!pq.isFull());
    assert(pq.getSize() == 0);

    bool threwEmptyDequeue = false;
    try {
        pq.dequeue();
    }
    catch (const std::runtime_error&) {
        threwEmptyDequeue = true;
    }
    assert(threwEmptyDequeue);

    bool threwEmptyPeek = false;
    try {
        pq.peek();
    }
    catch (const std::runtime_error&) {
        threwEmptyPeek = true;
    }
    assert(threwEmptyPeek);

    // 3. اختبار الإدراج بأولويات مختلفة والتحقق من أن الأصغر يخرج أولاً
    pq.enqueue(40);
    assert(pq.getSize() == 1);
    assert(pq.peek() == 40);

    pq.enqueue(10);
    assert(pq.peek() == 10);

    pq.enqueue(30);
    pq.enqueue(20);
    assert(pq.getSize() == 4);
    assert(pq.isFull());
    assert(!pq.isEmpty());
    assert(pq.peek() == 10);

    // 4. اختبار الامتلاء ورمي overflow_error
    bool threwFullEnqueue = false;
    try {
        pq.enqueue(5);
    }
    catch (const std::overflow_error&) {
        threwFullEnqueue = true;
    }
    assert(threwFullEnqueue);

    // 5. اختبار الإخراج بالترتيب التصاعدي للأولوية
    assert(pq.dequeue() == 10);
    assert(pq.getSize() == 3);
    assert(!pq.isFull());
    assert(pq.peek() == 20);

    assert(pq.dequeue() == 20);
    assert(pq.dequeue() == 30);
    assert(pq.dequeue() == 40);

    assert(pq.isEmpty());
    assert(!pq.isFull());
    assert(pq.getSize() == 0);

    bool threwAfterDrain = false;
    try {
        pq.peek();
    }
    catch (const std::runtime_error&) {
        threwAfterDrain = true;
    }
    assert(threwAfterDrain);

    std::cout << "ArrayBasedPriorityQueue tests passed!" << std::endl;
}
void testArrayBasedMinHeap() {
    // 1. اختبار الكومة الفارغة ورمي الاستثناء عند peek()
    ArrayBasedMinHeap<int> heap;
    assert(heap.getSize() == 0);

    bool threwEmptyPeek = false;
    try {
        heap.peek();
    }
    catch (const std::runtime_error&) {
        threwEmptyPeek = true;
    }
    assert(threwEmptyPeek);

    // pop() و deleteAt() على كومة فارغة أو فهرس خارج الحدود لا يسببان انهياراً
    heap.pop();
    heap.deleteAt(-1);
    heap.deleteAt(0);
    assert(heap.getSize() == 0);

    // 2. اختبار الإدراج والتوسع (resize) والحفاظ على خاصية MinHeap
    heap.insert(40);
    assert(heap.getSize() == 1);
    assert(heap.peek() == 40);

    heap.insert(10);
    assert(heap.peek() == 10);

    heap.insert(30);
    heap.insert(5);
    heap.insert(25);
    heap.insert(2);
    heap.insert(50);

    assert(heap.getSize() == 7);
    assert(heap.peek() == 2);

    // 3. اختبار Copy Constructor و Copy Assignment والنسخ الذاتي
    ArrayBasedMinHeap<int> copiedHeap(heap);
    assert(copiedHeap.getSize() == heap.getSize());
    assert(copiedHeap.peek() == heap.peek());

    ArrayBasedMinHeap<int> assignedHeap;
    assignedHeap.insert(999);
    assignedHeap = heap;
    assert(assignedHeap.getSize() == heap.getSize());
    assert(assignedHeap.peek() == heap.peek());

    // نسخ ذاتي
    assignedHeap = assignedHeap;
    assert(assignedHeap.getSize() == heap.getSize());
    assert(assignedHeap.peek() == heap.peek());

    // تعديل النسخة والتأكد من عدم تأثر الكومة الأصلية
    copiedHeap.pop();
    assert(copiedHeap.getSize() == 6);
    assert(copiedHeap.peek() == 5);
    assert(heap.getSize() == 7);
    assert(heap.peek() == 2);

    // 4. اختبار deleteAt() (آخر عنصر وفهرس داخلي)
    heap.deleteAt(heap.getSize() - 1);
    assert(heap.getSize() == 6);

    heap.deleteAt(1);
    assert(heap.getSize() == 5);
    assert(heap.peek() == 2);

    // 5. اختبار تفريغ الكومة تدريجياً عبر pop() والتحقق من الترتيب التصاعدي للأصغر
    int prevMin = heap.peek();
    heap.pop();
    while (heap.getSize() > 0) {
        int currentMin = heap.peek();
        assert(currentMin >= prevMin);
        prevMin = currentMin;
        heap.pop();
    }
    assert(heap.getSize() == 0);

    bool threwAfterClear = false;
    try {
        heap.peek();
    }
    catch (const std::runtime_error&) {
        threwAfterClear = true;
    }
    assert(threwAfterClear);

    std::cout << "ArrayBasedMinHeap tests passed!" << std::endl;
}
void testArrayBasedDeque() {
    // 1. اختبار السعة غير الصالحة والاستثناءات عند الفراغ
    bool threwInvalidCap = false;
    try {
        ArrayBasedDeque<int> badDeque(0);
    }
    catch (const std::invalid_argument&) {
        threwInvalidCap = true;
    }
    assert(threwInvalidCap);

    ArrayBasedDeque<int> dq(4);
    assert(dq.isEmpty());
    assert(!dq.isFull());
    assert(dq.getSize() == 0);

    bool threwEmptyPopFront = false;
    try {
        dq.popFront();
    }
    catch (const std::runtime_error&) {
        threwEmptyPopFront = true;
    }
    assert(threwEmptyPopFront);

    bool threwEmptyPeekBack = false;
    try {
        dq.peekBack();
    }
    catch (const std::runtime_error&) {
        threwEmptyPeekBack = true;
    }
    assert(threwEmptyPeekBack);

    // 2. اختبار الإضافة من الأمام والخلف والاطلاع
    dq.pushBack(20);   // [20]
    dq.pushFront(10);  // [10, 20]
    dq.pushBack(30);   // [10, 20, 30]
    dq.pushFront(5);   // [5, 10, 20, 30]

    assert(!dq.isEmpty());
    assert(dq.isFull());
    assert(dq.getSize() == 4);
    assert(dq.peekFront() == 5);
    assert(dq.peekBack() == 30);

    // 3. اختبار الامتلاء ورمي overflow_error
    bool threwFullPush = false;
    try {
        dq.pushBack(99);
    }
    catch (const std::overflow_error&) {
        threwFullPush = true;
    }
    assert(threwFullPush);

    // 4. اختبار Copy Constructor والـ Copy Assignment والاستقلالية
    ArrayBasedDeque<int> copiedDeque(dq);
    assert(copiedDeque.getSize() == 4);
    assert(copiedDeque.peekFront() == 5);
    assert(copiedDeque.peekBack() == 30);

    ArrayBasedDeque<int> assignedDeque(2);
    assignedDeque = dq;
    assert(assignedDeque.getSize() == 4);
    assert(assignedDeque.peekFront() == 5);
    assert(assignedDeque.peekBack() == 30);

    // نسخ ذاتي
    assignedDeque = assignedDeque;
    assert(assignedDeque.getSize() == 4);

    // تعديل النسخة والتأكد من عدم تأثر الأصل
    assert(copiedDeque.popFront() == 5);
    assert(copiedDeque.popBack() == 30);
    assert(copiedDeque.getSize() == 2);
    assert(dq.getSize() == 4);
    assert(dq.peekFront() == 5);
    assert(dq.peekBack() == 30);

    // 5. اختبار الإخراج حتى يصبح فارغاً مجدداً
    assert(dq.popFront() == 5);
    assert(dq.popBack() == 30);
    assert(dq.popFront() == 10);
    assert(dq.popBack() == 20);
    assert(dq.isEmpty());
    assert(dq.getSize() == 0);

    std::cout << "ArrayBasedDeque tests passed!" << std::endl;
}

int main() {



    /* 
    testOpenAddressingHashTable();
    testLinkedListBasedStack();
    testLinkedListBasedQueue();
    testLinkedListBasedPriorityQueue();
    testLinkedListBasedDeque();
    testLinkedList();
    testHandMadeVector();
    testGraph();
    testCircularList();
    testChainingHashTable();
    testBinaryTree();
    testArrayBasedDeque();
    testArrayBasedMinHeap();
    testArrayBasedPriorityQueue();
    testArrayBasedQueue();
    testArrayBasedStack();
    testBinarySearchTree();
    return 0;
    */
}