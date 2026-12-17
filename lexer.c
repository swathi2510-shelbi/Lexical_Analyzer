#include<stdio.h>
#include "lexer.h"
#include<string.h>
#include <ctype.h>

int check_keyword(char *word)
{
	char *keywords[]={"int","char","float","double","if","else","while","for","return","void","break","continue"};

	int i;

	for(i=0;i<12;i++)
	{
		if(strcmp(word,keywords[i])==0)
		{
			return 1;
		}
	}
	return 0;
}
void analyze_file(char *filename)
{
	FILE *fp;
	int ch;
	int next;
	
        
        char word[100];
	int i;

	fp=fopen(filename,"r");

	if(fp==NULL)
	{
		perror("Error");
		return ;
	
	}
           
        while((ch=fgetc(fp))!=EOF)
        {
		//preprocessor directive
          if(ch == '#')
	  {
		  printf("PREPROCESSOR DIRECTIVE : #");
		  while((ch=fgetc(fp)) != EOF && ch != '\n')
		  {
			  printf("%c",ch);
		  }
		  printf("\n");
	  }
	
		//character
           
	  else if(isalpha(ch) || ch =='_')
          {
            i=0;
             word[i++] = ch;

             while((ch=fgetc(fp)) != EOF && (isalnum(ch) || ch == '_'))
             {
                     if(i<99)
                     {
                             word[i++]=ch;
                     }
            }
             word[i] = '\0';

             if(check_keyword(word))
             {
                     printf("KEYWORD : %s\n",word);
             }
             else
             {
                     printf("IDENTIFIER : %s\n",word);
             }

             if(ch!= EOF)
             {
                     ungetc(ch,fp);
             }
          }
	  //digit
       else if(isdigit(ch))
       {
         i=0;
	 word[i++]=ch;
	

		while((ch=fgetc(fp)) != EOF && isdigit(ch))
		 {
		 if(i<99)
		 {
			 word[i++]=ch;
		 }
		 }

		if(ch == '.')
                 {
                       if(i< 99 )
		       {
			       word[i++]=ch;
		       }
		       while((ch=fgetc(fp)) != EOF && isdigit(ch))
		       {
			       if(i<99)
			       {
				       word[i++] = ch;
			       }
		       }
		 }
		 
	 word[i] = '\0';
	 
	 printf("CONSTANT : %s\n",word);

	 if(ch != EOF)
	 {
		 ungetc(ch,fp);
	 }
       }

       // comment
        
	  else if(ch == '/')
	  {
		  next = fgetc(fp);

		  if(next == '/')
		  {
			  printf("COMMENT : // ");

			  while((ch = fgetc(fp)) != EOF && ch != '\n')
			  {
				  printf("%c",ch);
			  }
			  printf("\n");
		  }
		  //multiline comment
		  else if(next == '*')
		  {
			  printf("COMMENT : /*");

			  while((ch=fgetc(fp))!=EOF)
			  {
				  printf("%c",ch);

				  if(ch == '*')
				  {
					  next=fgetc(fp);
					  if(next== '/')
					  {
						  printf("/");
						  break;
					  }
					  else if(next != EOF)
					  {
						  ungetc(next,fp);
					  }
				  }
			  }
			  printf("\n");
		  }
		  else
		  {
			  if(next != EOF)
			  {
				  ungetc(next,fp);
			  }
			  printf("OPERATOR : /\n");
		  }
		  }
	  

	  //operator
       
       else if(ch == '+' || ch == '-' || ch == '*'  ||  ch == '=' || ch == '%' || ch == '<' || ch == '>' || ch == '!' || ch == '&' || ch == '|')
       {
	  next = fgetc(fp);

	  if(next == '=' || next == '+' || next == '-'|| (ch == '&' && next == '&') || (ch == '|' && next == '|'))
	  {
		  printf("OPERATOR : %c%c\n",ch,next);
	  }
	  else
	  {
	printf("OPERATOR : %c\n",ch);
	   
	if(next != EOF)
	{
		ungetc(next,fp);
	}
	  }
       }
          

       //special symbol
       else if (ch == '(' || ch == ')' || 
		ch == '{' || ch == '}' ||
	        ch == ';' || ch == ',' || 
	        ch == '[' || ch == ']' )
       {
         printf("SPECIAL SYMBOL : %c\n",ch);
       }
       // character constant
	  else if (ch == '\'')
	  {
		  printf("CHARACTER CONSTANT : '");

		  ch= fgetc(fp);
		  printf("%c",ch);

		  ch=fgetc(fp);
		  printf("%c\n",ch);
	  }
       //string literal
      else if(ch == '"')
      {
       printf("STRING LITERAL : ");

       while((ch =fgetc(fp)) != EOF && ch != '"')
       {
	       printf("%c",ch);
       }
       if(ch ==EOF)
       {
	       printf("\nLEXICAL ERROR: Unterminated string literal\n");
       }
       else
       {
       printf("\n");
       }

      }
	  else
	  {
		  if(!isspace(ch))
		  {
			  printf("LEXICAL ERROR:Invalid character '%c'\n",ch);
		  }



	}
	}
	fclose(fp);
}




