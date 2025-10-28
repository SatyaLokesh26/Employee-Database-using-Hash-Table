#include <stdio.h>
#include <string.h>
#define SIZE 10

struct Employee {
    int id;
    char name[30];
    char department[30];
};

struct Employee hashTable[SIZE];

void initTable() {
    for (int i = 0; i < SIZE; i++) {
        hashTable[i].id = -1;
    }
}

int hashFunction(int id) {
    return id % SIZE;
}

void insertEmployee(int id, char name[], char department[]) {
    int index = hashFunction(id);
    int i = 0;
    while (hashTable[(index + i) % SIZE].id != -1 && i < SIZE) {
        i++;
    }
    if (i == SIZE) {
        printf("Hash table full!\n");
        return;
    }
    index = (index + i) % SIZE;
    hashTable[index].id = id;
    strcpy(hashTable[index].name, name);
    strcpy(hashTable[index].department, department);
    printf("Employee inserted at index %d\n", index);
}

void searchEmployee(int id) {
    int index = hashFunction(id);
    int i = 0;
    while (i < SIZE) {
        int cur = (index + i) % SIZE;
        if (hashTable[cur].id == id) {
            printf("Employee found: %d, %s, %s\n", hashTable[cur].id,
                   hashTable[cur].name, hashTable[cur].department);
            return;
        }
        i++;
    }
    printf("Employee not found.\n");
}

void deleteEmployee(int id) {
    int index = hashFunction(id);
    int i = 0;
    while (i < SIZE) {
        int cur = (index + i) % SIZE;
        if (hashTable[cur].id == id) {
            hashTable[cur].id = -1;
            printf("Employee deleted.\n");
            return;
        }
        i++;
    }
    printf("Employee not found.\n");
}

void displayEmployees() {
    printf("\n--- Employee Table ---\n");
    for (int i = 0; i < SIZE; i++) {
        if (hashTable[i].id != -1)
            printf("Index %d -> ID: %d, Name: %s, Dept: %s\n", i,
                   hashTable[i].id, hashTable[i].name, hashTable[i].department);
        else
            printf("Index %d -> Empty\n", i);
    }
}

int main() {
    initTable();
    insertEmployee(101, "Alice", "HR");
    insertEmployee(202, "Bob", "Finance");
    insertEmployee(303, "Charlie", "IT");

    displayEmployees();

    searchEmployee(202);
    deleteEmployee(101);
    displayEmployees();

    return 0;
}
