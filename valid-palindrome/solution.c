#include <string.h>
#include <ctype.h>
#include <stdbool.h>

bool isPalindrome(char* s) {
    if (s == NULL || s[0] == '\0') {
        return true;
    }

    int left = 0;
    int right = strlen(s) - 1;
    
    while (left < right) {
        while (left < right && isalnum(s[left]) == false) {
            left++;
        } 
        
        while (left < right && isalnum(s[right]) == false) {
            right--;
        } 
        
        if (tolower(s[left]) != tolower(s[right])) {
            return false;
        }

        left++;
        right--;
    }

    return true;
}