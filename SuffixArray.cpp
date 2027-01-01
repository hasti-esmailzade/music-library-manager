#include "SuffixArray.h"
#include <vector>

bool compareRanks(const SuffixRank &a, const SuffixRank &b)
{
    if (a.rank[0] == b.rank[0])
    {
        return a.rank[1] < b.rank[1];
    }
    return a.rank[0] < b.rank[0];
}

void merge(SuffixRank *suffixes, int left, int mid, int right)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;

    std::vector<SuffixRank> leftArr(n1), rightArr(n2);

    for (int i = 0; i < n1; i++)
    {
        leftArr[i] = suffixes[left + i];
    }
    for (int i = 0; i < n2; i++)
    {
        rightArr[i] = suffixes[mid + 1 + i];
    }

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2)
    {
        if (compareRanks(leftArr[i], rightArr[j]))
        {
            suffixes[k++] = leftArr[i++];
        }
        else
        {
            suffixes[k++] = rightArr[j++];
        }
    }

    while (i < n1)
    {
        suffixes[k++] = leftArr[i++];
    }
    while (j < n2)
    {
        suffixes[k++] = rightArr[j++];
    }
}

void mergeSort(SuffixRank *suffixes, int left, int right)
{
    if (left < right)
    {
        int mid = left + (right - left) / 2;
        mergeSort(suffixes, left, mid);
        mergeSort(suffixes, mid + 1, right);
        merge(suffixes, left, mid, right);
    }
}

void buildSuffixArray(const char *text, int n, int *suffixArray)
{
    SuffixRank suffixes[MAX_LEN];
    int rank[MAX_LEN];

    for (int i = 0; i < n; i++)
    {
        suffixes[i].index = i;
        suffixes[i].rank[0] = text[i] - 'a';
        suffixes[i].rank[1] = (i + 1 < n) ? (text[i + 1] - 'a') : -1;
    }

    mergeSort(suffixes, 0, n - 1);

    for (int k = 4; k < 2 * n; k *= 2)
    {
        int currentRank = 0;
        int previousRank = suffixes[0].rank[0];
        suffixes[0].rank[0] = currentRank;
        rank[suffixes[0].index] = 0;

        for (int i = 1; i < n; i++)
        {
            if (suffixes[i].rank[0] == previousRank &&
                suffixes[i].rank[1] == suffixes[i - 1].rank[1])
            {
                previousRank = suffixes[i].rank[0];
                suffixes[i].rank[0] = currentRank;
            }
            else
            {
                previousRank = suffixes[i].rank[0];
                suffixes[i].rank[0] = ++currentRank;
            }
            rank[suffixes[i].index] = i;
        }

        for (int i = 0; i < n; i++)
        {
            int nextIndex = suffixes[i].index + k / 2;
            suffixes[i].rank[1] = (nextIndex < n) ? suffixes[rank[nextIndex]].rank[0] : -1;
        }

        mergeSort(suffixes, 0, n - 1);
    }

    for (int i = 0; i < n; i++)
    {
        suffixArray[i] = suffixes[i].index;
    }
}

bool matchPattern(const char *text, const char *pattern, int start)
{
    int i = 0;
    while (pattern[i] != '\0' && text[start] != '\0')
    {
        if (pattern[i] != text[start])
            return false;
        i++;
        start++;
    }
    return pattern[i] == '\0';
}

int searchPattern(const char *text, const char *pattern, int *suffixArray, int n)
{
    int left = 0, right = n - 1;

    while (left <= right)
    {
        int mid = (left + right) / 2;
        if (matchPattern(text, pattern, suffixArray[mid]))
        {
            return suffixArray[mid];
        }
        else
        {
            int i = 0, a = suffixArray[mid];
            while (pattern[i] != '\0' && text[a] != '\0')
            {
                if (pattern[i] < text[a])
                {
                    right = mid - 1;
                    break;
                }
                else if (pattern[i] > text[a])
                {
                    left = mid + 1;
                    break;
                }
                i++;
                a++;
            }
        }
    }

    return -1;
}

int countWord(const char *text, const char *pattern, int *suffixArray, int n)
{
    int left = 0, right = n - 1;
    int firstOccurrence = -1;

    while (left <= right)
    {
        int mid = (left + right) / 2;

        if (matchPattern(text, pattern, suffixArray[mid]))
        {
            firstOccurrence = mid;
            right = mid - 1; // Continue searching on the left
        }
        else
        {
            int i = 0, a = suffixArray[mid];
            while (pattern[i] != '\0' && text[a] != '\0')
            {
                if (pattern[i] < text[a])
                {
                    right = mid - 1;
                    break;
                }
                else if (pattern[i] > text[a])
                {
                    left = mid + 1;
                    break;
                }
                i++;
                a++;
            }
        }
    }

    if (firstOccurrence == -1)
    {
        return 0; // Pattern not found
    }

    int count = 0;
    for (int i = firstOccurrence; i < n; i++)
    {
        if (matchPattern(text, pattern, suffixArray[i]))
        {
            count++;
        }
        else
        {
            break; // Stop if the pattern doesn't match
        }
    }

    return count;
}
