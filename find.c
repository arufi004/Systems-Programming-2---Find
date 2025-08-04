/*  
PROGRAMMER:             Anthony Rufin
PANTHER ID:				6227314

CLASS:    				COP4338 
SECTION:                U02
SEMESTER:               Spring 2023
CLASSTIME:              M/W 3:30-4:45 pm

PROJECT:                Programming Assignment 2
DUE:                    February 22, 2023

CERTIFICATION:          I understand FIU's academic policies, and I certify that this work is my 
                        own and that none of it is the work of any other person.

CLASS DESCRIPTION:      This is the find program. This serves as the main class and handles all of the arguments that the user inputs,
						along with searching a series of inputted strings for a matching pattern. 

*/


#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>
void swap(char* arr[], int i, int j){
	void* temp = arr[i];
	arr[i] = arr[j];
	arr[j] = temp;
}
char *strstr_fully_matched(char *haystack, char *needle) {
  char *rv;
  char padded_needle[strlen(needle) + 3];
  padded_needle[0] = ' ';
  strcpy(padded_needle + 1, needle);
  padded_needle[strlen(needle) + 1] = ' ';
  padded_needle[strlen(needle) + 2] = '\0';
  if (!strncmp(haystack, padded_needle + 1, strlen(needle) + 1)) {
    return haystack; // needle is at the beginning
  }
  if ((rv = strstr(haystack, padded_needle)) != NULL) {
    return rv + 1; // needle is at the middle.
  }
  padded_needle[strlen(needle) + 1] = '\0';
  if ((rv = strstr(haystack, padded_needle)) != NULL &&
      rv[strlen(padded_needle)] == '\0') {
    return rv + 1; // needle is at the end.
  }
  return NULL;
}
void book_s_qsort(char*v[], int left, int right){
  int i, last;
  if(left >= right)
    return;
  swap(v, left, left + (right-left)/2);
  last = left;
  for(i = left+1; i <= right;i++)
    if(strcmp(v[i],v[left]) < 0){
      swap(v, ++last, i);
	}
  swap(v, left, last);
  book_s_qsort(v, left, last-1);
  book_s_qsort(v, last+1, right);
}
void error(char* message){
	printf("%s\n", message);
}
char* lineptr[1000];
char* strstr_updated(char* haystack, char* needle, int match){
	if(match)
		return strstr_fully_matched(haystack, needle);
	else
		return strstr(haystack, needle);
}
int main(int argc, char* argv[]){
	int except = 0, number = 0, sort = 0, reverse = 0, match = 0,first = 0, ignoreCase = 0, partial = 0;
	if(argc < 2){
		error("fatal error: too few arguments");
		return 1;
	}
	int i = 1;
	while(argc != 2){
		char* current_arg = argv[i++];
		if(current_arg[0] != '-'){
			error("fatal error: illegal CLAs");
			return 2;
		}
		while(*++current_arg){
			switch(*current_arg){
				case 'x': case 'X'://exclude
				except = 1;
				break;
				case 'n': case 'N'://number
				number = 1;
				break;
				case 's': case 'S'://alphabetica
				sort = 1;
				break;
				case 'r': case 'R'://reverse
				reverse = 1;
				break;
				case 'm': case 'M'://match
				match = 1;
				break;
				case 'c': case 'C'://ignore case of words
				ignoreCase = 1;
				break;
				case 'f': case 'F'://first occurence
				first = 1;
				break;
				case 'p': case 'P'://partial
				partial = 1;
				break;
				default: 
				error("fatal error: illegal option entered");
				return 3;
			}
		}argc--;
	}
	char* pattern = argv[i];
	printf("pattern is %s, n = %d, s = %d, r = %d, m = %d, x = %d, c = %d, f = %d, p = %d\n", pattern, number,
						sort, reverse, match, except, ignoreCase, first, partial);
	if(reverse && sort){
		error("fatal error: can't use -r and -s in the same execution");
		return 4;
	}
	if(first && except){
		error("fatal error: can't use -f and -x in the same execution");
		return 5;		
	}
	if(partial && except){
		error("fatal error: can't use -p and -x in the same execution");
		return 6;		
	}
	//input stream read operation...
	char line[1000];
	i = 0;
	while (fgets(line, 1000, stdin)) {
		
		if(line[strlen(line) - 1] == '\n')
			line[strlen(line) - 1] = '\0';//drop the new line
		
		lineptr[i++] = strdup(line);
	}
	//char* temp[1000];
	//char* temp2[1000];
	if(!sort && !reverse){
		for(int j = 0; j < i; j++){
			char* result;
			result = strstr_updated(lineptr[j], pattern, match);
			/*
			if(!ignoreCase){
				result = strstr_updated(lineptr[j], pattern, match);
				
			}else{
				
				//strcpy(temp, lineptr[j]);
				char* temp = strdup(lineptr[j]);
				toLowerCase(temp);
				printf("%s\n", temp[j]);
				char* temp2 = strdup(pattern);
				//strcpy(temp2, pattern);
				toLowerCase(temp2);
				printf("%s\n", pattern);
				printf("%s\n", temp2);
				result = strstr_updated(temp,temp2, match);
				
			}*/
			
			int y = -1 *(lineptr[j] - result);
			char* line_no = (char*) malloc(10);
			sprintf(line_no, "%d. ", (j+1));
			//if pattern is found and -x doesn't exist
			//or if pattern is missing and -x exists
			//then print the line in the output
			if(result && !except || !result && except){//result != except
				if(first){
		
					printf("%s@%d: %s\n", number? line_no:"", y, lineptr[j]);
				}else
					printf("%s%s\n", number? line_no:"", lineptr[j]);
			}
				
		}
	}else if(sort){
		book_s_qsort(lineptr, 0, i - 1);
		for(int j = 0; j < i; j++){
			char* result = strstr_updated(lineptr[j], pattern, match);
			int y = -1 *(lineptr[j] - result);
			char* line_no = (char*) malloc(10);
			sprintf(line_no, "%d. ", (j+1));
			if(result && !except || !result && except){//result != except
				if(first){
					
					printf("%s@%d: %s\n", number? line_no:"", y, lineptr[j]);
				}else
					printf("%s%s\n", number? line_no:"", lineptr[j]);
			}
		}
	}else{//reversed //fix this
		//int k = 0;
		for(int j = i - 1; j >= 0; j--){
			char* result = strstr_updated(lineptr[j], pattern, match);
			int y = -1 *(lineptr[j] - result);
			char* line_no = (char*) malloc(10);
			sprintf(line_no, "%d. ", (j+1));
			//if pattern is found and -x doesn't exist
			//or if pattern is missing and -x exists
			//then print the line in the output
			if(result && !except || !result && except){//result != except
				if(first){
					
					printf("%s@%d: %s\n", number? line_no:"", y, lineptr[j]);
				}else
					printf("%s%s\n", number? line_no:"", lineptr[j]);
			}
		}
	}
	
	
	
	
	
	return 0;//no error occured!
}

void toLowerCase(char s[]){
	for(int i = 0; i < strlen(s) - 1; i++){
		s[i] = tolower(s[i]);
		
	}
		
}