#pragma once
#include <iostream>
#define MAX_LEN 1000

struct SuffixRank {
    int index;
    int rank[2];
};

void buildSuffixArray(const char* text, int n, int* suffixArray);
bool compareRanks(const SuffixRank &a, const SuffixRank &b);
void merge(SuffixRank* suffixes, int left, int mid, int right);
void mergeSort(SuffixRank* suffixes, int left, int right);
bool matchPattern(const char* text, const char* pattern, int start);
int searchPattern(const char* text, const char* pattern, int* suffixArray, int n);
int countWord(const char* text, const char* pattern, int* suffixArray, int n);