#include <stdio.h>
#include <string.h>

#define MAX_FILES 10
#define MAX_BLOCKS 50

// File structure
struct File {
    char name[20];
    int size;
    int blocks[10];  // index block (stores block numbers)
    int blockCount;
};

struct File files[MAX_FILES];
int disk[MAX_BLOCKS] = {0}; // 0 = free, 1 = allocated
int fileCount = 0;

// Create file using indexed allocation
void createFile() {
    if (fileCount >= MAX_FILES) {
        printf("File limit reached!\n");
        return;
    }

    char name[20];
    int size;

    printf("Enter file name: ");
    scanf("%s", name);

    // Check duplicate
    for (int i = 0; i < fileCount; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File already exists!\n");
            return;
        }
    }

    printf("Enter number of blocks needed: ");
    scanf("%d", &size);

    int allocated = 0;

    for (int i = 0; i < MAX_BLOCKS && allocated < size; i++) {
        if (disk[i] == 0) {
            disk[i] = 1;
            files[fileCount].blocks[allocated] = i;
            allocated++;
        }
    }

    if (allocated < size) {
        printf("Not enough space!\n");
        // rollback
        for (int i = 0; i < allocated; i++) {
            disk[files[fileCount].blocks[i]] = 0;
        }
        return;
    }

    strcpy(files[fileCount].name, name);
    files[fileCount].size = size;
    files[fileCount].blockCount = size;

    fileCount++;
    printf("File created successfully using Indexed Allocation!\n");
}

// Delete file
void deleteFile() {
    char name[20];
    printf("Enter file name to delete: ");
    scanf("%s", name);

    for (int i = 0; i < fileCount; i++) {
        if (strcmp(files[i].name, name) == 0) {
            // free blocks
            for (int j = 0; j < files[i].blockCount; j++) {
                disk[files[i].blocks[j]] = 0;
            }

            // shift files
            for (int j = i; j < fileCount - 1; j++) {
                files[j] = files[j + 1];
            }

            fileCount--;
            printf("File deleted successfully!\n");
            return;
        }
    }

    printf("File not found!\n");
}

// Display files
void displayFiles() {
    if (fileCount == 0) {
        printf("No files available!\n");
        return;
    }

    printf("\n--- Files ---\n");
    for (int i = 0; i < fileCount; i++) {
        printf("File: %s\n", files[i].name);
        printf("Blocks: ");
        for (int j = 0; j < files[i].blockCount; j++) {
            printf("%d ", files[i].blocks[j]);
        }
        printf("\n\n");
    }
}

// Search file
void searchFile() {
    char name[20];
    printf("Enter file name to search: ");
    scanf("%s", name);

    for (int i = 0; i < fileCount; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("\nFile Found!\n");
            printf("File Name: %s\n", files[i].name);
            printf("Blocks: ");
            
            for (int j = 0; j < files[i].blockCount; j++) {
                printf("%d ", files[i].blocks[j]);
            }
            printf("\n");

            return;
        }
    }

    printf("File not found!\n");
}
// Show disk status
void displayDisk() {
    printf("\nDisk Status:\n");
    for (int i = 0; i < MAX_BLOCKS; i++) {
        printf("%d ", disk[i]);
    }
    printf("\n");
}

// Main menu
int main() {
    int choice;

    while (1) {
        printf("\n--- Indexed File System ---\n");
		printf("1. Create File\n");
		printf("2. Delete File\n");
		printf("3. Search File\n");
		printf("4. Display Files\n");
		printf("5. Show Disk\n");
		printf("6. Exit\n");
		

		printf("Enter your choice: ");
		scanf("%d", &choice);
        switch (choice) {
    		case 1: createFile(); break;
    		case 2: deleteFile(); break;
    		case 3: searchFile(); break;   // ?? add this
    		case 4: displayFiles(); break;
    		case 5: displayDisk(); break;
    		case 6: return 0;
    		default: printf("Invalid choice!\n");
		}
    }
}
