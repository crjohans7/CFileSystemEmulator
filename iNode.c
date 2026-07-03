#include "iNode.h"

#include <stdlib.h>
#include <stdio.h>

struct iNode iNodeList[MAX_INODES];
size_t iNodeCount = 0;
uint32_t currentINode = 0;

char* unsigned32BitIntegerToString(uint32_t i) {
    int length = snprintf(NULL, 0, "%lu", (unsigned long)i); // 'fake' print to get length
    if(!length) return NULL;
    char* str = malloc(length + 1);
    if(!str) return NULL;
    snprintf(str, length + 1, "%lu", (unsigned long)i);
    return str;
}

void loadINodeList(const char* path) {
    FILE* fp = fopen(path, "rb");
    if(fp) {
        iNodeCount = fread(iNodeList, sizeof(struct iNode), MAX_INODES, fp);
        if(ferror(fp)) {
            printf("Error reading the iNode list, exiting program\n");
            fclose(fp);
            exit(EXIT_FAILURE);
        }
        // if(file empty)
        if(iNodeCount == 0) {
            struct iNode root = {.node = 0, .parentNode = 0, .type = 'd', .name = "root"};
            iNodeList[iNodeCount] = root;
            iNodeCount++;
            writeINodeFile(&root);
        }
        fclose(fp);
        return;
    }
    printf("Error loading the iNode list, exiting program\n");
    exit(EXIT_FAILURE);
}

void saveINodeList(const char* path) {
    FILE* fp = fopen(path, "wb");
    if(fp) {
        if(fwrite(iNodeList, sizeof(struct iNode), iNodeCount, fp) != iNodeCount) {
            printf("Error writing to the iNode list, exiting program\n");
            exit(EXIT_FAILURE);
        }
        fclose(fp);
        return;
    }
    printf("Error accessing the iNode list, exiting program\n");
    exit(EXIT_FAILURE);
}

void writeINodeFile(const struct iNode* node) {
    char* filename = unsigned32BitIntegerToString(node->node);
    FILE* fp = fopen(filename, "w");
    free(filename);
    if(fp) {
        fprintf(fp, "%lu\n%lu\n", (unsigned long)node->node, (unsigned long)node->parentNode);
        fclose(fp);
        return;
    }
    printf("Error writing %s's iNode file, exiting program\n", node->name);
    exit(EXIT_FAILURE);
}

void appendtoParentINode(const struct iNode* node) {
    char* filename = unsigned32BitIntegerToString(node->parentNode);
    FILE* fp = fopen(filename, "a");
    free(filename);
    if(fp) {
        fprintf(fp, "%lu ", (unsigned long)node->node);
        fclose(fp);
        return;
    }
    printf("Error appending %s's iNode to it's parent's file, exiting program\n", node->name);
    exit(EXIT_FAILURE);
}
