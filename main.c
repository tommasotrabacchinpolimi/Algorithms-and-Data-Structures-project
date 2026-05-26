#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define POOL_SIZE 100
typedef struct Constrain
{
	int minimum;
	int exact;
	char not_belong;
}Constrain;
Constrain constrains[64];
void dispatch();
int filtrate_word_complete(char* word, int l);
typedef struct Node
{
	struct Node* left;
	struct Node* right;
	void* middle;
	char c;
	char next_is_end;
	char already_filtered;
} Node;
void init_node(Node* node)
{
	node->left = NULL;
	node->right = NULL;
	node->middle = NULL;
	node->next_is_end = 0;
	node->already_filtered = 0;
}
Node* node_pool = NULL;
int node_pool_index = POOL_SIZE;
Node* TSTs[64];
int counts[64];
char* restrict must;
char** restrict must_not;
char* buffer;
char* tmp;
int chars_numbers_reference_word[64];
char* restrict reference_word;
int N;
int K;
int non_filtered_words = 0; 
int total_words = 0;
char are_constrains_active = 0;
void map_ascii_to_code(char* word)
{
	int i;
	for(i=0;i<K;i++)
	{
		if(word[i]>=48&&word[i]<=57)
		{
			word[i] = word[i] - 47;
		}
		else if(word[i]>=65&&word[i]<=90)
		{
			word[i] = word[i] - 54;
		}
		else if(word[i]>=97&&word[i]<=122)
		{
			word[i] = word[i] - 59;
		}
		else if(word[i]==45)
		{
			word[i] = 0;
		}
		else if(word[i]==95)
		{
			word[i] = 37;
		}
	}
}
void map_code_to_ascii(char* word)
{
	int i;
	for(i=0;i<K;i++)
	{
		if(word[i]>=1&&word[i]<=10)
		{
			word[i] = word[i] + 47;
		}
		else if(word[i]>=11&&word[i]<=36)
		{
			word[i] = word[i] + 54;
		}
		else if(word[i]>=38&&word[i]<=63)
		{
			word[i] = word[i] + 59;
		}
		else if(word[i]==0)
		{
			word[i] = 45;
		}
		else if(word[i]==37)
		{
			word[i] = 95;
		}
	}
}
void refillNodePool()
{
	node_pool = (Node*)malloc(sizeof(Node)*POOL_SIZE);
	node_pool_index = 0;
}
Node* getNodefromPool()
{
	if(node_pool_index==POOL_SIZE)
	{
		refillNodePool();
	}
	node_pool_index++;
	return node_pool+node_pool_index-1;
}
Node* tree_search(Node* node,char c)
{
	if(node==NULL)
	{
		return NULL;
	}
	if(c>node->c)
	{
		return tree_search(node->right,c);
	}
	else if(c<node->c)
	{
		return tree_search(node->left,c);
	}
	else
	{
		return node;
	}
}
Node* tree_insert_no_recursion(Node* node, char c,Node** inserted)
{
	if(node==NULL)
	{
		Node* new_node = getNodefromPool();
		init_node(new_node);
		new_node->c = c;
		*inserted = new_node;
		return new_node;
	}
	Node* to_return = node;
	while(1)
	{
		if(c>node->c)
		{
			if(node->right==NULL)
			{
				Node* new_node = getNodefromPool();
				init_node(new_node);
				new_node->c = c;
				*inserted = new_node;
				node->right = new_node;
				return to_return;
			}
			else
			{
				node = node->right;
			}
		}
		else if(c<node->c)
		{
			if(node->left==NULL)
			{
				Node* new_node = getNodefromPool();
				init_node(new_node);
				new_node->c = c;
				*inserted = new_node;
				node->left = new_node;
				return to_return;
			}
			else
			{
				node = node->left;
			}
		}
		else
		{
			*inserted = node;
			return to_return;
		}
	}
}
Node* _insert_(Node* source, Node* prec, char* word, int l,int skip)
{
	if(source==NULL)
	{
		Node* new_node = getNodefromPool();
		init_node(new_node);
		new_node->c = word[l];
		new_node = _insert_(new_node,prec,word,l,skip);
		return new_node;
	}
	Node* to_return = source;
	Node** inserted = (Node**)malloc(sizeof(Node*));
	*inserted = NULL;
	while(1)
	{
		if(source->c==word[l])
		{
			if(source->middle!=NULL)
			{
				if(source->next_is_end==0)
				{
					l++;
					prec = source;
					source = (Node*)source->middle;
				}
				else
				{
					int i;
					for(i=l+1;i<K;i++)
					{
						if(word[i]!=((char*)(source->middle))[i-l-1])
						{
							break;
						}
					}
					memcpy(tmp,source->middle,K-l-1);
					if(source->already_filtered==1)
					{
						source->already_filtered = 0;
					}
					else
					{
						non_filtered_words--;
					}	
					free(source->middle);
					source->middle = NULL;
					source->next_is_end = 0;
					_insert_(source,prec,word,l,i);
					memcpy(word+l+1,tmp,K-l-1);
					_insert_(source,prec,word,l,0);
					free(inserted);
					return to_return;
				}
			}
			else
			{
				if(l<skip)
				{
					Node* new_node = getNodefromPool();
					init_node(new_node);
					new_node->c = word[l+1];
					source->middle = new_node;
					prec = source;
					source = new_node;
					l++;
				}
				else
				{
					source->middle = (char*)malloc(sizeof(char)*(K-l-1));
					memcpy(source->middle,word+l+1,K-l-1);
					source->next_is_end = 1;
					if(are_constrains_active==1)
					{
						int res = filtrate_word_complete(word,0);
						if(res==1)
						{
							non_filtered_words++;
						}
						else
						{
							source->already_filtered = 1;
						}
					}
					else
					{
						non_filtered_words++;
					}
					free(inserted);
					return to_return;
				}
			}
		}
		else
		{
			if(l==1)
			{
				to_return = tree_insert_no_recursion(source,word[l],inserted);
			}
			else
			{
				prec->middle = tree_insert_no_recursion(source,word[l],inserted);
			}
			source = *inserted;
		}
	}
}
void insert(char* word)
{
	TSTs[(int)word[0]] = _insert_(TSTs[(int)word[0]],NULL,word,1,0);
}	

char _search_(Node* source,char* word,int l)
{
	if(source==NULL)
	{
		return 0;
	}
	else
	{
		if(word[l]>source->c)
		{
			return _search_(source->right,word,l);
		}
		else if(word[l]<source->c)
		{
			return _search_(source->left,word,l);
		}
		else
		{
			if(source->next_is_end==0)
			{
				return _search_((Node*)(source->middle),word,l+1);
			}
			else
			{
				if(memcmp(word+l+1,source->middle,K-l-1)==0)
				{
					return 1;
				}
				else
				{
					return 0;
				}
			}
		}
	}
}
char search(char* word)
{
	return _search_(TSTs[(int)word[0]],word,1);
}
void reset_constrains()
{
	int i,j;
	for(i=0;i<64;i++)
	{
		constrains[i].exact = -1;
		constrains[i].minimum = 0;
		constrains[i].not_belong = 0;
	}
	for(i=0;i<K;i++)
	{
		must[i] = 64;
		for(j=0;j<64;j++)
		{
			must_not[i][j] = 0;
		}
	}
	are_constrains_active = 0;
	non_filtered_words = 0;
}
void init_must_must_not()
{
	int i;
	must = (char*)malloc(sizeof(char)*K);
	must_not = (char**)malloc(sizeof(char*)*K);
	for(i=0;i<K;i++)
	{
		must_not[i] = (char*)malloc(sizeof(char)*64);
	}
}
void init_buffer()
{
	if(K<18)
	{
		buffer = (char*)malloc(sizeof(char)*18);
	}
	else
	{
		buffer = (char*)malloc(sizeof(char)*(K+1));
	}
	tmp = (char*)malloc(sizeof(char)*K);
}
void compute_comparison_and_update_constrains(char* comparison_result)
{
	int count[64][3];
	int i;
	memset(count,0,sizeof(count));
	for(i=0;i<K;i++)
	{
		if(reference_word[i]==buffer[i])
		{
			count[(int)buffer[i]][2]++;
			must[i] = buffer[i];
			comparison_result[i] = '+';
			count[(int)buffer[i]][0] = 2;
		}
	}
	for(i=0;i<K;i++)
	{
		if(count[(int)buffer[i]][2]>constrains[(int)buffer[i]].minimum)
		{
			constrains[(int)buffer[i]].minimum = count[(int)buffer[i]][2];
		}
	}
	for(i=0;i<K;i++)
	{
		if(reference_word[i]!=buffer[i])
		{
			if(chars_numbers_reference_word[(int)buffer[i]]==0)
			{
				constrains[(int)buffer[i]].not_belong = 1;
				must_not[i][(int)buffer[i]] = 1;
				comparison_result[i] = '/';
				count[(int)buffer[i]][0] = 1;
			}
			else
			{
				if(chars_numbers_reference_word[(int)buffer[i]]<=count[(int)buffer[i]][1]+count[(int)buffer[i]][2])
				{
					must_not[i][(int)buffer[i]] = 1;
					comparison_result[i] = '/';
					constrains[(int)buffer[i]].exact = count[(int)buffer[i]][1]+count[(int)buffer[i]][2];
				}
				else
				{
					must_not[i][(int)buffer[i]] = 1;
					comparison_result[i] = '|';
					count[(int)buffer[i]][1]++;
					count[(int)buffer[i]][0] = 2;
					if(constrains[(int)buffer[i]].minimum<count[(int)buffer[i]][1]+count[(int)buffer[i]][2])
					{
						constrains[(int)buffer[i]].minimum = count[(int)buffer[i]][1]+count[(int)buffer[i]][2];
					}
				}
			}
		}
	}
}
void set_chars_numbers_reference_word()
{
	int i;
	for(i=0;i<64;i++)
	{
		chars_numbers_reference_word[i] = 0;
	}
	for(i=0;i<K;i++)
	{
		chars_numbers_reference_word[(int)reference_word[i]]++;
	}
}
void add_admissible_words()
{
	int tmp;
	while(1)
	{
		tmp = scanf("%s",buffer);
		if(tmp==EOF){exit(0);}
		if(buffer[0]=='+')
		{
			return;
		}
		else
		{
			map_ascii_to_code(buffer);
			insert(buffer);
			total_words++;
		}
	}
}
int filtrate_word_complete(char* word,int l)
{
	int i;
	memset(counts,0,sizeof(counts));
	for(i=0;i<K;i++)
	{
		counts[(int)word[i]]++;
		if(i>=l)
		{
			if(must[i]!=64&&word[i]!=must[i])
			{
				return 0;
			}
			if(must_not[i][(int)word[i]]==1)
			{
				return 0;
			}
			if(constrains[(int)word[i]].not_belong==1&&counts[(int)word[i]]!=0)
			{
				return 0;
			}
		}
	}
	for(i=0;i<64;i++)
	{
		if(constrains[i].exact!=-1&&counts[i]!=constrains[i].exact)
		{
			return 0;
		}
		if(constrains[i].minimum>counts[i])
		{
			return 0;
		}
	}
	return 1;
}
void _filtrate_all_words_(Node* source,char* word,int l)
{
	if(source->right!=NULL)
	{
		char tmp = word[l];
		word[l] = source->right->c;
		_filtrate_all_words_(source->right,word,l);
		word[l] = tmp;
	}
	if(source->left!=NULL)
	{
		char tmp = word[l];
		word[l] = source->left->c;
		_filtrate_all_words_(source->left,word,l);
		word[l] = tmp;
	}
	if(source->middle!=NULL)
	{
		if((must[l]!=64&&must[l]!=word[l])||must_not[l][(int)word[l]]==1||constrains[(int)word[l]].not_belong==1)
		{
		}
		else
		{
			if(source->next_is_end==0)
			{
				word[l+1] = ((Node*)(source->middle))->c;
				_filtrate_all_words_((Node*)(source->middle),word,l+1);
			}
			else
			{
				memcpy(word+l+1,source->middle,K-l-1);
				if(are_constrains_active==0||source->already_filtered==0)
				{
					int res = filtrate_word_complete(word,l+1);
					if(res==0)
					{
						source->already_filtered = 1;
				
					}
					else
					{
						source->already_filtered = 0;
						non_filtered_words++;
					}
				}
			}
		}
	}
}
void filtrate_all_words()
{
	non_filtered_words = 0;
	int i;
	for(i=0;i<64;i++)
	{
		if((must[0]!=64&&must[0]!=i)||must_not[0][i]==1||constrains[i].not_belong==1)
		{
		}
		else
		{
			if(TSTs[i]!=NULL)
			{
				buffer[0] = i;
				buffer[1] = TSTs[i]->c;
				_filtrate_all_words_(TSTs[i],buffer,1);
			}
		}
	}
	are_constrains_active = 1;
}
void _print_non_filtered_words_(Node* source,char* word,int l)
{
	if(source->left!=NULL)
	{
		char tmp = word[l];
		word[l] = source->left->c;
		_print_non_filtered_words_(source->left,word,l);
		word[l] = tmp;
	}
	if(source->middle!=NULL)
	{
		if((must[l]!=64&&must[l]!=word[l])||must_not[l][(int)word[l]]==1||constrains[(int)word[l]].not_belong==1)
		{
		}
		else
		{
			if(source->next_is_end==0)
			{
				word[l+1] = ((Node*)(source->middle))->c;
				_print_non_filtered_words_((Node*)(source->middle),word,l+1);
			}
			else
			{
				memcpy(word+l+1,source->middle,K-l-1);
				if(are_constrains_active==0||source->already_filtered==0)
				{
					map_code_to_ascii(word);
					printf("%.*s\n", K, word);
					map_ascii_to_code(word);
				}
			}
		}
	}
	if(source->right!=NULL)
	{
		char tmp = word[l];
		word[l] = source->right->c;
		_print_non_filtered_words_(source->right,word,l);
		word[l] = tmp;
	}
}
void print_non_filtered_words()
{
	int i;
	for(i=0;i<64;i++)
	{
		if((must[0]!=64&&must[0]!=i)||must_not[0][i]==1||constrains[i].not_belong==1)
		{
		}
		else
		{
			if(TSTs[i]!=NULL)
			{
				buffer[0] = i;
				buffer[1] = TSTs[i]->c;
				_print_non_filtered_words_(TSTs[i],buffer,1);
			}
		}
	}
}
void play()
{
	int tmp;
	int attempts;
	reset_constrains();
	tmp = scanf("%s",buffer);
	if(tmp==EOF){exit(0);}
	memcpy(reference_word,buffer,K);
	map_ascii_to_code(reference_word);
	set_chars_numbers_reference_word();
	tmp = scanf("%i",&N);
	if(tmp==EOF){exit(0);}
	attempts = 0;
	char* comparison_result = (char*)malloc(sizeof(char)*K);
	while(1)
	{
		tmp = scanf("%s",buffer);
		if(tmp==EOF){exit(0);}
		if(buffer[0]=='+')
		{
			dispatch();
			continue;
		}
		map_ascii_to_code(buffer);
		char search_result = search(buffer);
		if(search_result==0)
		{
			printf("not_exists\n");
		}
		else
		{
			if(memcmp(reference_word,buffer,K)==0)
			{
				printf("ok\n");
				break;
			}
			else
			{
				compute_comparison_and_update_constrains(comparison_result);
				printf("%.*s\n", K, comparison_result);
				filtrate_all_words();
				printf("%i\n",non_filtered_words);
				attempts++;
				if(attempts==N)
				{
					printf("ko\n");
					break;
				}
			}
		}
	}
	free(comparison_result);
	return;
}
void dispatch()
{
	if(strcmp(buffer,"+nuova_partita")==0)
	{
		play();
	}
	else if(strcmp(buffer,"+inserisci_inizio")==0)
	{
		add_admissible_words();
	}
	else if(strcmp(buffer,"+stampa_filtrate")==0)
	{
		print_non_filtered_words();
	}
}
void init_TSTs()
{
	memset(TSTs,0,sizeof(TSTs));
}
int main()
{	
	int tmp;
	
	reset_constrains();
	tmp = scanf("%i",&K);
	if(tmp==EOF){exit(0);}
	init_buffer();
	init_TSTs();
	reference_word = (char*)malloc(sizeof(char)*K);
	init_must_must_not();
	add_admissible_words();
	while(1)
	{
		dispatch();
		tmp = scanf("%s",buffer);
		if(tmp==EOF){
			exit(0);
		}
	}
	return 0;
}
