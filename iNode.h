#ifndef INODE_H
#define INODE_H

#include <stdint.h>
#include <stddef.h>

#define MAX_INODES 100 // includes root
#define MAX_NODE_NAME_LENGTH 33 // includes terminating null-character

struct iNode {
    uint32_t node;
    uint32_t parentNode;
    char type;
    char name[MAX_NODE_NAME_LENGTH];
};

extern struct iNode iNodeList[MAX_INODES];
extern size_t iNodeCount;
extern uint32_t currentINode; // working directory

void loadINodeList(const char* path);
void saveINodeList(const char* path);
void writeINodeFile(const struct iNode* node);
void appendtoParentINode(const struct iNode* node);

#endif
