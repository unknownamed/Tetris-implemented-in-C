#include <stdio.h>
#include <stdlib.h>
//#include <signal.h>
#include <string.h>
//#include <sys/time.h>
//#include <sys/ioctl.h>
//#include <sys/types.h>
#include <time.h>

#define True 1//가독성을 위해 True False 만듬
#define False 0

//getch() _kbhit() 모든 운영체제 호환
#ifdef _WIN32
#include <windows.h> //system("cls")를 위해 필요 - 화면 갱신하려고
#include <conio.h>// getch() 함수를 위해 필요 - 게임할때 문자 보이면 이상하니깐 문자가 입력 받을때 화면에 안보이고 입력 받으려고
//_kbhit()으로 블록은 계속 1초마다 떨어져야하기 때문에 getch()는 입력을 기다리니깐 프로세스가 막힘 
//키보드 입력이 존재하는지 안하는지 True False반환 함수, True면 게임의 조작키 입력값을 버퍼에서 getch()로 끄집어오면됨 
#else
#include <termios.h>//터미널 설정 바꿔야해서
#include <unistd.h>//STDIN_FILENO는 Unix는 입출력조차도 파일로 다루어서 여기에 정의됨 표준입출력(키보드)
#include <fcntl.h>// fcntl()를 사용하기 위해, 윈도우에서 일부만 동작하는 헤더파일, 리눅스 맥에서 가능
// Linux/macOS용 getch()와 유사한 기능 함수
int getch(void){//getch()는 window.h에만 존재하는 함수라서 코드 덜 고치려고 이름 같게 만듬
    struct termios current, new;//termios라는 터미널 설정 구조체 2개 선언
	//현재의 터미널 정보, 바뀔 터미널 정보 저장할곳	
	//나중에 함수 끝나고 터미널 설정 그대로 복원시켜야함 
    int ch;//getchar()를 이용하는 함수인데 getchar의 반환값(아스키코드값 int반환)
    tcgetattr(STDIN_FILENO, &current);// 현재 터미널 정보 저장
    new = current;
    //ICANON(getchar()같이 엔터쳐야 입력받음) ECHO (getchar()같이 입력할때 문자가 보임) 비활성화
    new.c_lflag &= ~(ICANON | ECHO);//비트로 설정 저장, 두 설정 모두 비활성화하는 코드
	//or후 not연산으로 2개의 설정만 비활성화하고 and연산으로 현재 코드에서 딱 2개의 설정 비트만 끔
    //새 터미널 설정 적용 getch()처럼 동작 입력 바로 들어가고 문자안보임
    tcsetattr(STDIN_FILENO, TCSANOW, &new);//키보드입력 표준입출력 , tcsanow즉시 적용, getch()와 같은 동작 터미널 설정
    ch = getchar();
    //복원
    tcsetattr(STDIN_FILENO, TCSANOW, &current);
    return ch;//window의 getch()의 반환값도 int 아스키코드임
}

int _kbhit(void){//맥 리눅스 용 _kbhit
    struct termios current, new;//터미널 설정 저장공간, 현재 터미널 설정, 바꿀 터미널 설정
    int ch;//입력문자 저장할곳
    int currentfile;//현재 파일 상태를 저장할곳

    //터미널의 현재 정보 가져오기
    tcgetattr(STDIN_FILENO, &current);
    
    //터미널 정보 가져오고 설정 변경 getch()처럼 입력값을 판별하기, 입력값 안보이고, 입력 엔터 안쳐도 받아지고
    new = current;//터미널 설정을 바꾸기 위해 new에 담고 변화
    new.c_lflag &= ~(ICANON | ECHO);//icanon(엔터쳐야 받아지는 모드) 입력값 엔터안쳐도 받아지고, echo(입력값 화면에 보이는 모드) 입력값 안보이고
    tcsetattr(STDIN_FILENO, TCSANOW, &new);//즉시 입력부분 터미널 설정 적용,getch()처럼 입력받아지게 만듬

	//입력을 받는다고 프로세스를 멈추지 않게 바꿈
    currentfile = fcntl(STDIN_FILENO, F_GETFL, 0);//파일 설정함수(상태값 가져오기, 설정 적용하기), 표준입력(키보드)의 상태을 가져온다
    fcntl(STDIN_FILENO, F_SETFL, currentfile | O_NONBLOCK);//프로세스를 입력받는다고 멈추지 않음, 현재파일에 버퍼에 입력이 없으면 그냥 넘어가게 설정함 

	//입력을 받았는지 안받았는지 판별 getchar()사용, 입력 없으면 EOF, 입력있으면 문자에 맞는 아스키코드
    ch = getchar();//표준입력(키보드)도 파일이라 끝나면 입력이 없으면 EOF(-1)반환, 

    //터미널 복원
    tcsetattr(STDIN_FILENO, TCSANOW, &current);//터미널 설정 복원
    fcntl(STDIN_FILENO, F_SETFL, currentfile);//기존 걸로 복원

    //입력이 있다면 True 없다면 False 반환
    if(ch != EOF){//EOF(-1)이 반환되지 않았다는것은 getchar()반환 아스키코드값이 들어왔다는거 입력이 있다는 거임
        ungetc(ch, stdin);//읽은 문자를 다시 버퍼에 되돌림
        return True;//원래 _kbhit()반환값이 True False라서 똑같이 동작하도록 맞춰줌
    }
	else{
		return False;//EOF(-1)이 반환되었을때는 입력이 없다는 거임, 원래 _kbhit()반환값이 True False라서 똑같이 동작하도록 맞춰줌	
	}
	
	return 0;
}
#endif

/* 타이머  */
#define CCHAR 0
#ifdef CTIME
#undef CTIME
#endif
#define CTIME 1

/* 왼쪽, 오른쪽, 아래, 회전  */
#define LEFT 0
#define RIGHT 1
#define DOWN 2
#define ROTATE 3


/* 블록 모양 */
#define I_BLOCK 0
#define	T_BLOCK 1
#define S_BLOCK 2
#define Z_BLOCK 3


#define L_BLOCK 4
#define J_BLOCK 5
#define O_BLOCK 6

/* 게임 시작, 게임 종료 */
#define GAME_START 0
#define GAME_END 1

/*

 * 블록 모양(I, T, S, Z, L, J, O) 
 * 4*4 배열의 2차원 배열
 * 모든 블록의 모양을 표시
 *
 * 블록의 모양을 표시
 * 왼쪽, 오른쪽, 아래, 회전 
 * 4*4 배열의 2차원 배열
 * 모든 블록의 모양을 표시
 *
 * 4*4*4 배열의 3차원 배열
 */


char i_block[4][4][4] = {
    {  // 첫 번째 회전 상태
        {1, 1, 1, 1}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0} },
    {  // 두 번째 회전 상태
        {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1} },
    {  // 세 번째 회전 상태
        {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {1, 1, 1, 1} },
    {  // 네 번째 회전 상태
        {1, 0, 0, 0}, {1, 0, 0, 0}, {1, 0, 0, 0}, {1, 0, 0, 0} }
};

char t_block[4][4][4] =
	{
			{{1, 0, 0, 0},   {1, 1, 0, 0},   {1, 0, 0, 0},   {0, 0, 0, 0}},
			{{1, 1, 1, 0},   {0, 1, 0, 0},   {0, 0, 0, 0},   {0, 0, 0, 0}},
			{{0, 0, 1, 0},   {0, 1, 1, 0},   {0, 0, 1, 0},   {0, 0, 0, 0}},
			{{0, 0, 0, 0},   {0, 1, 0, 0},   {1, 1, 1, 0},   {0, 0, 0, 0}}
	};


char s_block[4][4][4] =
	{
			{{1, 0, 0, 0},   {1, 1, 0, 0},   {0, 1, 0, 0},   {0, 0, 0, 0}},
			{{0, 1, 1, 0},   {1, 1, 0, 0},   {0, 0, 0, 0},   {0, 0, 0, 0}},
			{{0, 1, 0, 0},   {0, 1, 1, 0},   {0, 0, 1, 0},   {0, 0, 0, 0}},
			{{0, 0, 0, 0},   {0, 1, 1, 0},   {1, 1, 0, 0},   {0, 0, 0, 0}}

	};

char z_block[4][4][4] =
	{
			{{0, 1, 0, 0},   {1, 1, 0, 0},   {1, 0, 0, 0},   {0, 0, 0, 0}},
			{{1, 1, 0, 0},   {0, 1, 1, 0},   {0, 0, 0, 0},   {0, 0, 0, 0}},
			{{0, 0, 1, 0},   {0, 1, 1, 0},   {0, 1, 0, 0},   {0, 0, 0, 0}},
			{{0, 0, 0, 0},   {1, 1, 0, 0},   {0, 1, 1, 0},   {0, 0, 0, 0}}

	};

char l_block[4][4][4] =
	{
			{{1, 0, 0, 0},   {1, 0, 0, 0},   {1, 1, 0, 0},   {0, 0, 0, 0}},
			{{1, 1, 1, 0},   {1, 0, 0, 0},   {0, 0, 0, 0},   {0, 0, 0, 0}},
			{{0, 1, 1, 0},   {0, 0, 1, 0},   {0, 0, 1, 0},   {0, 0, 0, 0}},
			{{0, 0, 0, 0},   {0, 0, 1, 0},   {1, 1, 1, 0},   {0, 0, 0, 0}}

	};

char j_block[4][4][4] =
	{
			{{0, 1, 0, 0},   {0, 1, 0, 0},   {1, 1, 0, 0},   {0, 0, 0, 0}},
			{{1, 0, 0, 0},   {1, 1, 1, 0},   {0, 0, 0, 0},   {0, 0, 0, 0}},
			{{1, 1, 0, 0},   {1, 0, 0, 0},   {1, 0, 0, 0},   {0, 0, 0, 0}},
			{{0, 0, 0, 0},   {0, 0, 0, 0},   {1, 1, 1, 0},   {0, 0, 1, 0}}
	};


char o_block[4][4][4] =
	{
			{{1, 1, 0, 0},   {1, 1, 0, 0},   {0, 0, 0, 0},   {0, 0, 0, 0}},
			{{1, 1, 0, 0},   {1, 1, 0, 0},   {0, 0, 0, 0},   {0, 0, 0, 0}},
			{{1, 1, 0, 0},   {1, 1, 0, 0},   {0, 0, 0, 0},   {0, 0, 0, 0}},
			{{1, 1, 0, 0},   {1, 1, 0, 0},   {0, 0, 0, 0},   {0, 0, 0, 0}}

	};


/* 테트리스 판을 2차원 배열로 표현
 * 2차원 배열의 2차원 배열
 * 모든 블록의 모양을 표시
 *
 * 20*8 배열
 * 모든 블록의 모양을 표시
 * 모든 블록의 모양을 표시*/

char tetris_table[19][10];

/* 게임 종료 땨마다
 * 이름과 득점수와 
 * 날짜와 시간과 순위를 저장
 * */
struct result
{
	char name[30];
	long point;
	int year;
	int month;
	int day;
	int hour;
	int min;
	int rank;
}temp_result;

int block_number = 0;  /*블록 번호*/
int next_block_number = 0; /*다음 블록 번호 */
int block_state = 0; /*블록 상태, 왼쪽, 오른쪽, 아래, 회전  */

int x = 3, y = 0; /*블록의 위치*/

int game = GAME_END; /*게임 시작, 게임 종료*/
long best_point = 0; /* 최고 점수*/

long point = 0; /* 현재 점수*/

int display_menu(void); /* 메뉴 표시*/

int num_record = 0;

int level = 1;

double level_time = 1.0;//1초가 1단계의 블록이 자동으로 떨어지는 초

int total_num_deleted_line = 0;

typedef struct result Record;

typedef struct Linked_List{
	Record record;
    struct Linked_List* next;
} Linked_List;//삽입만 일어나서 동적으로 받고 단일 연결리스트 

Linked_List* head = NULL;//리스트는 처음 시작을 알아야함, 처음에는 비어있음

//모든 운영체제 호환
Linked_List* New_Record(void){//리스트 노드 만드는 함수
	
	Linked_List* temp = (Linked_List*)malloc(sizeof(Linked_List));

	if (temp == NULL) {
        printf("Error: Memory allocation failed.\n");//메모리 할당 실패했을때
        return NULL;
    }

	return temp;
}

//모든 운영체제 호환
void Update_Rank(void){//랭킹 최신화 함수
    
	Linked_List* current = head;//첫노드부터 전체 랭킹을 정해줌, 전부 순회

    current->record.rank = 1;//첫 노드는 내림차순 정렬이라 무조건 1등
    long prev_point = current->record.point;//이전 등수의 점수 저장, 처음에는 비교를 위해 제일 높은 1등 랭킹의 점수 저장
    int rank = 1;//1등부터 랭킹을 매김(동점이면 등수가 겹칠수 있음)

	current = current -> next;//1번노드 랭크매겨서 2번노드부터

    while(current != NULL){//리스트의 끝이 아니라면 다시 반복

		if(current->record.point != prev_point){//현재 점수가 앞의 랭킹의 점수보다 작다면, 이미 내림차순으로 정렬되어있어서 같은지 다른지만보면됨
            rank++;//점수가 더 작다면 후위 등수 주기
        } 
        
		current->record.rank = rank;//점수에 맞는 랭크 부여
        prev_point = current->record.point;//다음 반복에서 비교하기 위해 지금 랭킹의 점수로 최신화
        current = current->next;//다음 노드로 넘김
    }
}

//모든 운영체제 호환
void Insert_UserData_to_List(){//유저 데이터를 점수를 기준으로 내림차순 list에 삽입
    
	Linked_List* temp = New_Record();//유저 데이터를 담은 노드하나 생성

    temp->record = temp_result;//유저 데이터 복사
    temp->next = NULL;//맨뒤에 삽입될수도 있어서 기본값 NULL

    // 빈 리스트거나, 제일 크다면 맨앞에 삽입
    if(head == NULL || head->record.point <= temp->record.point){
        temp->next = head;//맨앞에 삽입되고 뒤에 기존 리스트
        head = temp;//head 최신화
		Update_Rank();//삽입후 랭크 최신화
        return;
    }

    //제일 안클경우 몇번째에 넣을지 점수크기 비교해서 찾는 함수
    Linked_List* current = head;
    while(current->next != NULL && current->next->record.point > temp->record.point){
		//노드가 존재하고, 노드의 기록이 현재 기록보다 크면 내림차순 만족
        current = current->next;//다음 노드 확인
    }

    temp->next = current->next;//기존 리스트 유지를 위해 다음 노드 삽입
    current->next = temp;//내림차순에 만족하는 노드 다음에 순서에 맞게 새 노드 삽입
	Update_Rank();//삽입후 랭크 최신화
}

//모든 운영체제 호환
void search_result(void){//입력한 이름과 같은 이름의 기록을 10개씩 한화면에 보여주는 함수
    
	char search_name[30];//찾을 이름 저장할곳

    while(1){
        
		#ifdef _WIN32
    	(void)system("cls");//메뉴 화면 지우기
		#else
    	(void)system("clear");//윈도우 cls가 다른운영체제는 clear임
		#endif
		
		printf("\n\n\t\t\t\tText Tetris (The name can be up to 29 characters long.)\n");
		printf("\t\t\t=========================================================================\n");
        printf("\t\t\t\tFind Name : ");

        if(scanf("%s", search_name) == True){//29개의 문자로 입력이 제대로 들어와 저장되었을때
			int buffer;//버퍼에 값이 남아있으면 오류를 일으킬수도있음
			while ((buffer = getchar()) != '\n' && buffer != EOF);
			break;
		}
		else{			
			int buffer;//버퍼에 값이 남아있으면 오류를 일으킬수도있음
			while ((buffer = getchar()) != '\n' && buffer != EOF);
		}
    }

    printf("\t\t\t=========================================================================\n");
    printf("\t\t\t\tPress any key to Search Start...\n");
    getch();

    int page = 1;//기본 첫페이지를 보여줌, 랭킹이 높은순으로

    while(1) {
        int num_same_name = 0;//같은 이름의 개수
        Linked_List* current = head;//리스트라 처음부터 순회해야함 시작점을 알아야 접근가능

		//10개씩 페이지로 나오기 위해 계산 때문에 1번돌림
        while(current != NULL){//다음리스트가 있다면
            if(strcmp(current->record.name, search_name) == 0){//현재 노드와 찾을 이름을 대조하고 , strcmp는 두 문자열이 같을때 0을 반환함
                num_same_name++;//같은 이름의 개수 하나 더 찾음
            }
            current = current->next;//다음 노드 검사
        }

        int total_page = (num_same_name + 9) / 10;//전체 페이지 개수
        int start = (page - 1) * 10 + 1;// 1 - 10, 11 - 20...
        int end = start + 9;
        int same_name_index = 0;//페이지에 나와야될 기록

		#ifdef _WIN32
    	(void)system("cls");//다음페이지로 넘어가기위해 현재 페이지 화면에서 지움
		#else
    	(void)system("clear");//윈도우 cls가 다른운영체제는 clear임
		#endif

        printf("\t\t\t=========================================================================\n");
        printf("\t\t\t|Rank  | Name                             | Score  | Date               |\n");
        printf("\t\t\t-------------------------------------------------------------------------\n");
		
		if(num_same_name == 0){//찾는 이름의 기록이 하나도 없다면
			page = 0;
			printf("\t\t\t\tNot Found Search Name.\n");
		}

		//페이지에 실제 출력하기 위해 1번 더 돌림
		current = head;//처음부터 이름이 같은것만, 다시 처음부터 순회해야함 

        while(current != NULL){//리스트의 끝이 아니라면
            if(strcmp(current->record.name, search_name) == 0){//문자열이 같다면
                same_name_index++;//페이지에 나와야될 기록
                if(same_name_index >= start && same_name_index <= end){//index가 이번 페이지에 출력되야한다면 출력
                    printf("\t\t\t|%-6d| %-33s| %-6ld | %04d-%02d-%02d %02d:%02d   |\n",
                        current->record.rank,
                        current->record.name,
                        current->record.point,
                        current->record.year,
                        current->record.month,
                        current->record.day,
                        current->record.hour,
                        current->record.min);
                }
            }
            current = current->next;//다음노드
        }

        printf("\n\t\t\t=========================================================================\n");
        printf("\t\t\tPage %d / %d\n", page, total_page);
		
		if(num_same_name == 0){//같은 이름이 없을때
			printf("\t\t\tEnter Page (0 - %d) | 0 (Exit) : ", total_page);
		}
		else{
			printf("\t\t\tEnter Page (1 - %d) | 0 (Exit) : ", total_page);			
		}
		
		int input;
        if(scanf("%d", &input) != True){//정수로 입력이 제대로 안들어갔다면
			int buffer;//강제종료 단축키나 입력의 끝 대비, 버퍼 비움
			while ((buffer = getchar()) != '\n' && buffer != EOF);
            continue;//다시 입력 받기
        }
        if(input == 0){//입력이 0 일떄만 메뉴로 돌아감
			break;	
		} 
        if(input >= 1 && input <= total_page){//입력된 페이지로 넘어감
			page = input;	
		} 
    }

	return;
}

//모든 운영체제 호환
void print_result(void){//기록을 10개씩 한화면에 보여주는 함수

    int page = 1;//처음에 첫 상위 10개의 기록 보여줌
	int total_page = (num_record + 9) / 10;//정수형이라 소수점 자리 날아감 1개만 있어도 1페이지 존재하기 위한 보수 +9

    while(1){//0입력시 제외 계속 페이지를 보여줌
		#ifdef _WIN32
    	(void)system("cls");//기존 화면 지움 - 다른 페이지를 보여주려고, 메뉴를 지우려고
		#else
    	(void)system("clear");//윈도우 cls가 다른운영체제는 clear임
		#endif

        int start = (page - 1) * 10 + 1;// 페이지당 10개의 기록, 1 - 10, 11 - 20...
        int end = start + 9;

		Linked_List* current = head;
        int record_index = 1;//첫번째부터 정렬 순서대로 전부 순회, 연결리스트라 무조건 첫번째부터 순회해야함

		printf("\t\t\t=========================================================================\n");
		printf("\t\t\t|Rank  | Name                             | Score  | Date               |\n");
		printf("\t\t\t-------------------------------------------------------------------------\n");

		if(num_record == 0){//찾는 이름의 기록이 하나도 없다면
			page = 0;
			printf("\t\t\t\tNot Found Record.\n");
		}

        while(current != NULL && record_index <= end){//리스트가 존재하고 현재 기록이 이번 페이지에 보여줘야하면 보여줌
            if(record_index >= start){//이번 페이지 범위에 맞으면 보여줌, 1부터 1씩증가하면서 돌아서 순서대로임
                printf("\t\t\t|%-6d| %-33s| %-6ld | %04d-%02d-%02d %02d:%02d   |\n",
                    current->record.rank,
                    current->record.name,
                    current->record.point,
                    current->record.year,
                    current->record.month,
                    current->record.day,
                    current->record.hour,
                    current->record.min);
            }
            current = current->next;//다음 기록으로 넘김
            record_index++;//다음 기록이 이번페이지에 표시해야하는지 검사를위해 인덱스를 증가시킴
        }

        printf("\n\t\t\t=========================================================================\n");
		printf("\t\t\tPage %d / %d\n", page, total_page);// 현재페이지/ 총 페이지

		int input;//사용자 입력 받는곳

        // 페이지 입력
		if(num_record == 0){//저장된 기록이 없을때
			printf("\t\t\tEnter Page (0 - %d) | 0 (Exit) : ", total_page);
		}
		else{
			printf("\t\t\tEnter Page (1 - %d) | 0 (Exit) : ", total_page);			
		}
        
		if(scanf("%d", &input) != 1){//사용자 입력을 받았는데 정수로 입력 안했을때
			int buffer;//강제종료 단축키나 입력의 끝 대비, 버퍼 비움
			while ((buffer = getchar()) != '\n' && buffer != EOF);
			continue;
        }
        if(input == 0){
            break;//랭킹보는곳에서 나가기
        }
        if(input >= 1 && input <= total_page){//존재하는 페이지내에서 원하는 페이지로 가기
            page = input;//페이지를 바꿈
        }
    }

	return;
}

//모든 운영체제 호환
void Name_Input(void){//이름 입력 함수
	
	#ifdef _WIN32
    (void)system("cls");//기존 화면 지움 - 메뉴를 지우려고
	#else
    (void)system("clear");//윈도우 cls가 다른운영체제는 clear임
	#endif

	printf("\n\n\t\t\t\tText Tetris (The name can be up to 29 characters long.)\n");
	printf("\t\t\t=========================================================================\n");
	printf("\t\t\t\tYour Name : ");
	
	while(1){
		if(scanf("%s", temp_result.name) == True){//29글자내의 문자로 입력이 제대로 들어왔다면
			int buffer;//강제종료 단축키나 입력의 끝 대비, 버퍼 비움
			while ((buffer = getchar()) != '\n' && buffer != EOF);
			break;//입력이 제대로 들어왔다면 시작
		}
		else{//입력이 제대로 들어오지 않았다면 
			int buffer;//강제종료 단축키나 입력의 끝 대비, 버퍼 비움
			while ((buffer = getchar()) != '\n' && buffer != EOF);
		}
	}

	printf("\t\t\t=========================================================================\n");
	printf("\t\t\t\tPress any key to Game Start...\n");
	
	getch();//사용자가 입력할때까지 기다림
}

//모든 운영체제 호환
void Print_GameOver(void){//Game Over 화면
	
	#ifdef _WIN32
    (void)system("cls");//테트리스 게임 화면 지우기
	#else
    (void)system("clear");//윈도우 cls가 다른운영체제는 clear임
	#endif
	
	printf("\n\n\t\t\t\tGame Over\n");
	printf("\t\t\t============================\n");
	printf("\t\t\t\tYour Name : %s\n", temp_result.name);
	printf("\t\t\t\tYour Score : %ld\n", point);
	printf("\t\t\t============================\n");
	printf("\t\t\t\tPress any key to Game Menu...\n");
	
	getch(); //사용자가 입력할때까지 기다림
}

int count_7_term = 0; //7개 블록이 다 돌았는지 체크

char block_set[7] = {I_BLOCK, T_BLOCK, S_BLOCK, Z_BLOCK, L_BLOCK, J_BLOCK, O_BLOCK}; //블럭 세트

char block[4][4]; //블록 모양을 저장할 배열

char rotation_state = 0; //블록 회전 상태, 0 - 3까지 존재

int Need_New_Block = True; //새 블록이 필요함, 처음에는 무조건 생성

char preview_table[6][6];//다음 블록 표시용 테이블

//모든 운영체제 호환
void Suffle_Block(void){//블럭을 랜덤순서로 재배열
	
	int i;
    for (i = 6; i > 0; i--){//뒤에서 부터 하나씩 섞기, 이미 섞은거는 제외하고 다시 섞기
        int j = rand() % (i + 1);
        int temp = block_set[i];
        block_set[i] = block_set[j];
        block_set[j] = temp;
    }
	
	count_7_term = 0; //블록이 섞였으니 카운트 초기화
}

//모든 운영체제 호환
#ifdef _WIN32
void GO_Cursor(int x, int y){//콘솔창 커서 위치를 입력값으로 옮김
    COORD pos = { (SHORT)x, (SHORT)y };//x, y 좌표는 COORD 구조체 내에서 SHORT 타입으로 정의됨
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}
#else
void GO_Cursor(int x, int y){
    printf("\033[%d;%dH", y+1, x+1);//ANSI라는 특수문자가 콘솔에서 제어를 하는 명령어로 동작함, 커서를 y,x좌표로 변경 
	//행과 열은 1부터 시작 나는 window코드 전부를 0기준으로 짰으니 1만 더해줌
    fflush(stdout);//printf도 버퍼에 저장한후 출력하기 때문에 원래 버퍼 어느정도 쌓여야 출력함, 그러면 바로 특수문자로 명령하는데
	//명령이 적용안되서 커서가 바로 안움직이니 출력강제함수 fflush를 사용
}
#endif

//모든 운영체제 호환
void Hide_Cursor(void){// 콘솔창 커서 숨기기, 게임에 방해되서 게임할때만 없앰
#ifdef _WIN32
   CONSOLE_CURSOR_INFO cursorInfo;//커서 정보 구조체 크기, 보이는지 안보이는지
    GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);//현재 커서 정보
	cursorInfo.bVisible = FALSE;//콘솔창 커서 안보이게하기
	SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);//바뀐 커서 정보 적용
#else
    printf("\033[?25l");//커서 l이 비활성화임 숨기라는 ANSI 특수문자 명령어
    fflush(stdout);//표준 출력 버퍼에 printf는 저장되서 버퍼를 바로 비우는것, 바로 출력해서 특수문자 명령 적용
#endif
}

//모든 운영체제 호환
void Show_Cursor(void){//콘솔창 커서 보이게 하기, 게임에 방해되서 게임할때만 없앰
#ifdef _WIN32
    CONSOLE_CURSOR_INFO cursorInfo;//커서 정보 구조체 크기, 보이는지 안보이는지
    GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);//현재 커서 정보 
	cursorInfo.bVisible = TRUE;//콘솔창 커서 보이게하기
	SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);//바뀐 커서 정보 적용
#else
    printf("\033[?25h");//커서 h가 활성화임 보이게하라는 ANSI 특수문자 명령어
    fflush(stdout);//바로 적용
#endif
}

//모든 운영체제 호환
void Set_Preview_Map(){//미리보기 맵의 벽위치를 저장하는 함수
	
	int i, j;
	for(i = 0; i < 6; i++){
		for(j = 0; j < 6; j++){
			if(i == 0 || j == 0 || j == 5 || i == 5){
				preview_table[i][j] = 7;//벽, 0 - 6 랜덤 블록
			}
			else{
				preview_table[i][j] = 8;//맵 
			}
		}
	}
	
	return; 
}

//모든 운영체제 호환
void Print_Preview_Map(void){//미리보기 맵의 벽만 출력하는 함수

	int i, j; 
	for(i = 0; i < 6; i++){
		for(j = 0; j < 6; j++){
			if(preview_table[i][j] == 7){
				GO_Cursor(11*2 + j*2, i);//블록이 있는 곳만 덮어쓰기, 게임판 옆에 출력
				printf("□");
			}
		}
	}
	
	return;	
}

//모든 운영체제 호환
void Set_Map(void){//맵의 벽위치를 저장하는 함수

	int i, j;
	for(i = 0; i < 19; i++){
		for(j = 0; j < 10; j++){
			if(i == 18 || j == 0 || j == 9){
 				tetris_table[i][j] = 7;//벽, 0 - 6 랜덤 블록
			}
			else{
				tetris_table[i][j] = 8;//맵(빈칸)
			}
		}
	}
	
	return; 
}

//모든 운영체제 호환
void Print_Map(void){//맵의 벽만 출력하는 함수
	 
	for(int i = 0; i < 19; i++){
		for(int j = 0; j < 10; j++){
			GO_Cursor(j*2, i);
			if(tetris_table[i][j] == 7){
				printf("□");
			}
			else if(tetris_table[i][j] >= 0 && tetris_table[i][j] <= 6){//블록 번호는 0 - 6까지 존재
				printf("■");//블록이 있는 곳은 블록 모양으로 출력
			}
			else if(tetris_table[i][j] == 8){
				printf("  ");
			}
		}
	}
	
	return;	
}

//모든 운영체제 호환
void Get_Block_Status(int block_num, int rotation_state){//블록 모양을 가져오는 함수

	switch(block_num){//블록 번호에 따라 블록 모양을 반환
        case I_BLOCK:
			for(int i = 0; i < 4; i++){
				for(int j = 0; j < 4; j++){
					block[i][j] = i_block[rotation_state][i][j];//블록 모양을 block 배열에 저장
				}
			}
			break;
        case T_BLOCK: 
			for(int i = 0; i < 4; i++){
				for(int j = 0; j < 4; j++){
					block[i][j] = t_block[rotation_state][i][j];
				}
			}
			break;
        case S_BLOCK: 
			for(int i = 0; i < 4; i++){
				for(int j = 0; j < 4; j++){
					block[i][j] = s_block[rotation_state][i][j];
				}
			}
			break;
        case Z_BLOCK: 
			for(int i = 0; i < 4; i++){
				for(int j = 0; j < 4; j++){
					block[i][j] = z_block[rotation_state][i][j];
				}
			}
			break;
        case L_BLOCK: 
			for(int i = 0; i < 4; i++){
				for(int j = 0; j < 4; j++){
					block[i][j] = l_block[rotation_state][i][j];
				}
			}
			break;
        case J_BLOCK: 
			for(int i = 0; i < 4; i++){
				for(int j = 0; j < 4; j++){
					block[i][j] = j_block[rotation_state][i][j];
				}
			}
			break;
        case O_BLOCK: 
			for(int i = 0; i < 4; i++){
				for(int j = 0; j < 4; j++){
					block[i][j] = o_block[rotation_state][i][j];
				}
			}
			break;
	}
}

//모든 운영체제 호환
void Print_Block(int x, int y){//원하는 좌표에 블록 모양을 출력하는 함수
	
	Get_Block_Status(block_number, rotation_state);//현재 블록 모양을 가져옴

	for(int i = 0; i < 4; i++){
    	for(int j = 0; j < 4; j++){
			if(block[i][j] == 1){
				GO_Cursor(x*2 + j*2, y + i);//블록이 있는 곳만 덮어쓰기
				printf("■");
			}
		}
    }
}

//모든 운영체제 호환
void Remove_Block(int x, int y){//원하는 위치의 블록을 지우는 함수
	
	Get_Block_Status(block_number, rotation_state);//현재 블록 모양을 가져옴

	for(int i = 0; i < 4; i++){
		for(int j = 0; j < 4; j++){
			if(block[i][j] == 1){
				GO_Cursor(x*2 + j*2, y + i);//블록이 있는 곳만 덮어쓰기
				printf("  ");//블록을 지움
			}
		}
	}
}

//모든 운영체제 호환
void Remove_Preview_Block(void){//현재 미리보기 블럭을 지우는 함수

	Get_Block_Status(next_block_number, 0);//현재 블록 모양을 가져옴

	for(int i = 0; i < 4; i++){
		for(int j = 0; j < 4; j++){
			if(block[i][j] == 1){
				GO_Cursor(12*2 + j*2, 1 + i);//현재 미리보기 블록이 있는 곳만 덮어쓰기
				printf("  ");//블록을 지움
			}
		}
	}
}

//모든 운영체제 호환
int Can_Move(int check_x, int check_y){

    for(int i = 0; i < 4; i++){
        for(int j = 0; j < 4; j++){
            if(block[i][j] == 1){//블록이 움직여서 만들어질 곳
                int move_x = check_x + j;
                int move_y = check_y + i;
				
				//충돌 검사
                if(move_x < 0 || move_x >= 10 || move_y < 0 || move_y >= 19){//움직이려는 곳이 테트리스 맵의 배열 인덱스 범위 내인가?
					return False;
				}
                if(tetris_table[move_y][move_x] != 8){//빈칸이 아님, 못 움직이는 곳 0 - 6 블록, 7 벽, 8 빈칸
					return False;
				}
            }
        }
    }
    return True;
}

//모든 운영체제 호환
int Can_Move_Left(void){
	return Can_Move(x - 1, y);
}

//모든 운영체제 호환
int Can_Move_Right(void){
	return Can_Move(x + 1, y);
}

//모든 운영체제 호환
int Can_Move_Down(void){
	return Can_Move(x, y + 1);
}

//모든 운영체제 호환
int Can_Rotate(void){
	int new_rotation_state = (rotation_state + 1) % 4; //다음 회전 상태

	char temp[4][4]; //현재 블록 모양을 임시로 저장할 배열
	for(int i = 0; i < 4; i++){
		for(int j = 0; j < 4; j++){
			temp[i][j] = block[i][j];
		}
	}

	Get_Block_Status(block_number, new_rotation_state);//다음 회전 상태의 블록 모양을 가져옴

	int result = Can_Move(x, y);//회전된 블록으로 충돌 검사
	
	for(int i = 0; i < 4; i++){// 현재 블록으로 되돌리기
		for(int j = 0; j < 4; j++){
			block[i][j] = temp[i][j]; 
		}
	}

	return result;//회전 가능 여부 반환 True/False
}

//모든 운영체제 호환
void Move_Left(void){
	Remove_Block(x, y);//현재 블록을 지움
	x--;//블록의 x좌표를 왼쪽으로 이동
	Print_Block(x, y);//블록을 왼쪽으로 이동한 위치에 출력
}

//모든 운영체제 호환
void Move_Right(void){
	Remove_Block(x, y);//현재 블록을 지움
	x++;//블록의 x좌표를 오른쪽으로 이동
	Print_Block(x, y);//블록을 오른쪽으로 이동한 위치에 출력
}

//모든 운영체제 호환
void Move_Down(void){
	Remove_Block(x, y);//현재 블록을 지움
	y++;//블록의 y좌표를 아래로 이동
	Print_Block(x, y);//블록을 아래로 이동한 위치에 출력
}

//모든 운영체제 호환
void Rotate_Block(void){
	Remove_Block(x, y);//현재 블록을 지움
	rotation_state = (rotation_state + 1) % 4; //다음 회전 상태로 변경 0 - 3까지 존재
	Get_Block_Status(block_number, rotation_state);//회전된 블록 모양을 가져옴
	Print_Block(x, y);//회전된 블록을 현재 위치에 출력
}

//모든 운영체제 호환
void Drop_Block_bottom(void){
    while(Can_Move_Down() == True){//내려갈수 있으면 끝까지 내려감
        Move_Down();
    }
}

//모든 운영체제 호환
void Control_Block(char input){
    
	switch(input){
        case 'j':
        case 'J':
            if(Can_Move_Left() == True){
				Move_Left();
			}
            break;
        case 'l':
        case 'L':
            if(Can_Move_Right() == True){
				Move_Right();
			}
            break;
        case 'k':
        case 'K':
            if(Can_Move_Down() == True){
				Move_Down();
			}
            break;
        case 'i':
        case 'I':
            if(Can_Rotate() == True){
				Rotate_Block();
			}
            break;
        case 'a':
        case 'A':
            Drop_Block_bottom();//블록을 바닥으로 떨어뜨림
            break;
        case 'p':
        case 'P':
            game = GAME_END;
            break;
    }
}

//모든 운영체제 호환
void Print_New_Block(void){
	Get_Block_Status(block_number, 0);// 0이 첫번째 회전 상태, 0 - 3까지 존재
	Print_Block(x, y);//새 블록 출력
}

///모든 운영체제 호환
void Print_Next_Block(void){
	
	Get_Block_Status(next_block_number, 0);//다음 블럭 정보를 가져옴
	
	for(int i = 0; i < 4; i++){
    	for(int j = 0; j < 4; j++){
			if(block[i][j] == 1){
				GO_Cursor(12*2 + j*2, 1 + i);//블록이 있는 곳만 덮어쓰기
				printf("■");
			}
		}
    }
}//다음 블럭 출력

//모든 운영체제 호환
int Check_level_time_Drop(int game_set){//1초마다 블록이 떨어지는데, 1초를 체크하는 함수
	static clock_t last_drop_time = 0;//이 함수에서 초만 세는데 쓰이고, static이라 이전 떨어진 시간 기억함
	clock_t current_time = clock();

	clock_t check_drop_time = current_time - last_drop_time; //현재 시간과 마지막 드롭 시간 차이 계산

	if(game_set == 0){//새 게임이 시작했으면 기존의 떨어졌던 시간을 0으로 리셋해줘야함
		last_drop_time = 0;
		return 0;
	}

	if(last_drop_time == 0){//처음 측정때 시작
        last_drop_time = current_time; 
        return 0; 
    }

	//clock_t는 정수형이므로 초변환을 위해 CLOCKS_PER_SEC로 나누면 소수점 이하가 날아가서 실수 double로 형변환하여 정밀하게 계산
	if((double)check_drop_time / CLOCKS_PER_SEC >= level_time){//clock_t는 cpu시간 단위 틱이므로 초단위로 변환을 위해 CLOCKS_PER_SEC로 나눔
		last_drop_time = current_time;
		return 1; // 또는 True
	}
	return 0; // 또는 False
}

///모든 운영체제 호환
void Fix_Block(void){//움직이는 블록을 테트리스 맵에 추가하는 함수

	Get_Block_Status(block_number, rotation_state);//현재 블록 모양을 가져옴

	for(int i = 0; i < 4; i++){
		for(int j = 0; j < 4; j++){
			if(block[i][j] == 1){//블록이 있는 곳
				tetris_table[y + i][x + j] = block_number;//현재 움직이는 블록 번호로 테트리스 맵에 저장
			}
		}
	}	
}

///모든 운영체제 호환
int Check_Top(void){

	for(int i = 1; i < 9; i++){//맨 위 줄에 블록이 있는지 검사
		if(tetris_table[0][i] != 8){
			return True;
		}
	}

	return False; //맨 위 줄에 블록이 없으면 False 반환
}

///모든 운영체제 호환
int Check_Full_Line(void){//줄이 다 찼는지 검사

	for(int i = 1; i < 18; i++){//벽하고 최상단 제외 맵 검사
		
		int full_line = True;//줄마다 다찬게 있는지 확인하기 위해
		
		for(int j = 1; j < 9; j++){
			if(tetris_table[i][j] == 8){//빈칸을 찾으면 다음줄 검사
				full_line = False;
				break;
			}
		}
		
		if(full_line == True){//한줄이라도 다 찼으면 True 반환
			return True;
		}
	}

	return False;//한줄도 안 찼으면 False 반환
}

///모든 운영체제 호환
int Delete_Block_Line(void){//다 찬 줄 삭제하고 삭제한 줄 개수 반환

	int num_deleted_line = 0;//삭제한 줄 개수

	for(int i = 1; i < 18; i++){//벽하고 최상단 제외 맵 검사
		
		int full_line = True;//줄마다 다찬게 있는지 확인하기 위해
		
		for(int j = 1; j < 9; j++){
			if(tetris_table[i][j] == 8){//빈칸을 찾으면 다음줄 검사
				full_line = False;
				break;
			}
		}
		
		if(full_line == True){//한줄이라도 다 찼으면 삭제
			
			num_deleted_line++;//삭제한 줄 개수 증가

			for(int l = i; l > 0; l--){//사라진 줄 기준 위의 줄을 전부 내림, 삭제한 줄은 윗줄의 정보어 덮여써져서 없어짐
				for(int j = 1; j < 9; j++){//벽 제외 한줄정보
					tetris_table[l][j] = tetris_table[l - 1][j];//삭제한 줄의 윗줄이 한칸씩 내려옴
				}//맨 윗줄은 차있으면 게임오버라 무조건 비어있음
			}
		}
	}


	return num_deleted_line;//삭제한 줄 개수 반환
}

///모든 운영체제 호환
void Print_User_Status(void){
	GO_Cursor(11*2, 7);//맵 옆 미리보기 아래 출력
	printf("Current Level : %d", level);
	GO_Cursor(11*2, 9);
	printf("Level AutoDrop Time : %.1lf (second)", level_time);// 1.0 0.8 0.6이라서 소수점 한자리까지만 나오면됨
	GO_Cursor(11*2, 11);
	printf("Current Score : %ld", point);
	GO_Cursor(11*2, 13);
	printf("Best Score : %ld", best_point);
}

///모든 운영체제 호환
int Can_Print_New_Block(void){

	Get_Block_Status(block_number, rotation_state);//현재 블록 모양을 가져옴

	for(int i = 0; i < 4; i++){
		for(int j = 0; j < 4; j++){
			if(block[i][j] == 1){//블록이 있는 곳

				if(x + j < 0 || x + j >= 10 || y + i < 0 || y + i >= 19){//테트리스 맵의 배열 인덱스 범위 내인가?
					return False;
				}

				if(tetris_table[y + i][x + j] != 8){//빈칸이 아니면
					return False;
				}
			}
		}
	}

	return True;
}

///모든 운영체제 호환
int Find_Can_Print_New_Block(void){//새 블록을 생성할 수 있는 위치가 되도록 시도하는 함수

	for(int i = 1; i < 4; i++){//회전 상태를 바꿔가면서 검사
		rotation_state = i;// 1 - 3까지 다 돌려봄 0은 이미 함

		Get_Block_Status(block_number, rotation_state);

		for(int j = 0; j < 10; j++){//블록이 생성되는 줄이 될수 있는 모든곳을 검사
			x = j;

			if(Can_Print_New_Block() == True){//새 블록 충돌검사 놓을수 있다면 True 반환
				return True;//충돌이 없으면 True 반환
			}
		}
	}

	return False;//모든 경우가 안된다면 False 반환
}

//모든 운영체제 호환
void Caculate_point(int num_deleted_line){//1 - 4, 테트리스 블록 구조상 4개가 한번에 부술 수 있는 최대값임
  	//점수계산함수	
	int level_bonus = 0;//레벨에 따라 보너스 배율 있음

	if(level == 1){//몇 레벨인지 측정하여서 그에 맞는 보너스 배율를 부여
		level_bonus = 1;
	}
	else if(level == 2){
		level_bonus = 2;
	}
	else if(level == 3){
		level_bonus = 3;
	}

	if(num_deleted_line == 1){//한번에 1줄 삭제했다 줄당 1점
		point += level_bonus * (1 * num_deleted_line);
	}
	else if(num_deleted_line == 2){//한번에 2줄 삭제했다 줄당 10점
		point += level_bonus * (10 * num_deleted_line);
	}
	else if(num_deleted_line == 3){//한번에 3줄 삭제했다 줄당 100점
		point += level_bonus * (100 * num_deleted_line);
	}
	else if(num_deleted_line == 4){//한번에 4줄 삭제했다 줄당 1000점
		point += level_bonus * (1000 * num_deleted_line);
	}
}

void Caculate_Level(void){//삭제한 블록줄 수로 레벨을 계산하고 레벨에 맞는 시간을 부여해주는 함수
	
	if(0 <= total_num_deleted_line && total_num_deleted_line < 5){
		level = 1;
		level_time = 1.0;

	}
	else if(5 <= total_num_deleted_line && total_num_deleted_line < 10){
		level = 2;
		level_time = 0.8;
	}
	else if(10 <= total_num_deleted_line){
		level = 3;
		level_time = 0.6;
	}

}

//모든 운영체제 호환
int game_start(void){
	
	point = 0;//점수 0점부터 시작
	level = 1;//1단계부터 시작 3단계까지 존재 단계마다 0.2초씩 자동으로 떨어지는 초 차이남
	level_time = 1.0;//1초가 1단계의 블록이 자동으로 떨어지는 초, 1.0 0.8 0.6
	total_num_deleted_line = 0;//이번 게임에서의 총 삭제된 줄 수, 레벨을 이걸로 정함 

	Need_New_Block = True; //새 블록 생성 필요, 게임 시작시 새 블록 생성

	Name_Input();//게임 시작시 유저 이름 입력 받기

	srand(time(NULL));//랜덤 블록의 seed, 매판 달라짐 
	
	#ifdef _WIN32
    (void)system("cls");//메뉴 화면 지우기
	#else
    (void)system("clear");//윈도우 cls가 다른운영체제는 clear임
	#endif

	Hide_Cursor();//게임 시작시 안거슬리게 커서 숨기기
	Set_Map();//벽 정보 저장
	Print_Map();//벽 출력
	Set_Preview_Map();//벽 정보만 저장
	Print_Preview_Map();//미리보기 벽만 출력
	Suffle_Block();//블록을 랜덤 순서로 섞기, 블록이 처음에는 안섞여있기 때문에 섞어줌
	Print_User_Status();//유저 이름, 현재 점수, 최고 점수 출력
	Check_level_time_Drop(0);//저번에 떨어졌던 시간은 static이라 함수 내부에서 0을 인자로 받았을때만 다시 0으로 초기화시킴
	//매 게임마다 초기화 시켜줘야 처음에 바로 안떨어짐
    while(game == GAME_START){
    	
		Caculate_Level();//반복마다 레벨과 떨어져야하는 초 계산

		if(Check_Top() == True){//블록이 맨 위에 닿았는지 검사
				game = GAME_END;//게임 종료
				break;//게임 종료
		}

    	if(Need_New_Block == True){ //새 블록이 생성되었을 때만 실행
			x = 3;//블록의 x좌표 초기화
			y = 0;//블록의 y좌표 초기화
			rotation_state = 0;//블록 회전 상태 초기화
			
			//현재 블록과 다음블록 종류 정함
			block_number = block_set[count_7_term];//현재 블록 번호를 가져옴, 0 - 6까지 존재, 카운트 증가
			count_7_term++;//블록 카운트 증가, 다음 블록 번호를 가져오기 위해
			if(count_7_term >= 7){//블록이 7개가 다 돌았으면 다시 섞기
				Suffle_Block();//블록을 랜덤 순서로 섞기, 블록이 처음에는 안섞여있기 때문에 섞어줌
				count_7_term = 0;//블록 카운트 초기화
			}
			next_block_number = block_set[count_7_term];//다음 블록 번호를 가져옴, 0 - 6까지 존재

			if(Can_Print_New_Block() == False){//새 블록을 x, y 위치에 생성해도 되는지 충돌검사
				if(Find_Can_Print_New_Block() == False){//새 블록을 생성할 수 있는 위치가 되도록 x, rotation_state를 변경
					//모든 경우가 안된다면 게임 오버
					game = GAME_END;//게임 종료
				}
			}

			Print_New_Block();//현재 블럭 출력
			Print_Next_Block();//미리보기 블럭 출력

			Need_New_Block = False;//새 블럭 생성됨, 이 블럭이 고정되기전까지는 새 블럭 생성 안함 
    	}
		
		if(_kbhit() == True){//키보드 buffer에 입력이 있을때만 True 반환 
			char input = getch();
			Control_Block(input);//입력값에 따라 블록 조작
		}
		
		if(Check_level_time_Drop(1) == True){//블록이 단계에 맞는 초마다 바닥으로 떨어져야함 단계에 맞는 초를 체크/ 자동으로 초마다 하강
			if(Can_Move_Down() == True){//블록이 아래로 떨어질 수 있으면
				Move_Down();//블록을 아래로 이동
			}
		}
		
		if(Can_Move_Down() == False){//블록이 더이상 아래로 떨어질 수 없을 때 바로 바닥에 고정/ 바닥이면 바로 고정
			Fix_Block();//움직이는 블록을 테트리스 맵에 추가
			Remove_Preview_Block();//기존 미리보기 블록을 지움, 새 블록이 생성되면 미리보기 블록도 새로 출력해야함
			Need_New_Block = True;//새 블록 생성 필요
		}
		
		if(Check_Full_Line() == True){//줄이 다 찼는지 검사
			int num_deleted_line =  Delete_Block_Line();//다 찬 줄 삭제
			total_num_deleted_line += num_deleted_line;//삭제한 줄수 추가
			Print_Map();//맵 출력, 삭제된 줄이 있으면 맵이 바뀜
			Caculate_point(num_deleted_line);//한번에 삭제한 줄수에 따라 점수보기
			if(point > best_point){//현재 점수가 최고 점수보다 높으면 최고 점수 갱신
				best_point = point;
			}
			Print_User_Status();//현재 점수와 만약 현재 점수가 최고점이라면 최고점도 최신화
		}
	}

	time_t current = time(NULL);//1970년 1월 1일 이후 현재까지 초단위 반환

	struct tm* t = localtime(&current); //초를 year, month, day, hour, min으로 변환, localtime의 반환값 tm 구조체 포인터

	temp_result.year = t->tm_year + 1900; //현재 년도
	temp_result.month = t->tm_mon + 1; //현재 월, tm_mon은 0부터 시작하므로 +1
	temp_result.day = t->tm_mday; //현재 날짜
	temp_result.hour = t->tm_hour; //현재 시간
	temp_result.min = t->tm_min; //현재 분
	temp_result.point = point;//게임 종료시 현재 점수를 저장

	Insert_UserData_to_List();//게임 종료시 유저 이름과 점수 저장

	num_record++;//총 기록한 게임기록수

	Print_GameOver();

	Show_Cursor();//게임 종료시 커서 다시 보이게 하기
	    
	return 1;  
}

//모든 운영체제 호환
/* 메뉴 표시*/
int display_menu(void)
{
	// 
	int menu = 0;

	while(1)
	{
		#ifdef _WIN32
    	(void)system("cls");//메뉴 화면 지우기
		#else
    	(void)system("clear");//윈도우 cls가 다른운영체제는 clear임
		#endif

		printf("\n\n\t\t\t\tText Tetris");
		printf("\n\t\t\t============================");
		printf("\n\t\t\t\tGAME MENU\t\n");
		printf("\n\t\t\t============================");
		printf("\n\t\t\t   1) Game Start");
		printf("\n\t\t\t   2) Search history");
		printf("\n\t\t\t   3) Record Output");
		printf("\n\t\t\t   4) QUIT");
		printf("\n\t\t\t============================");
		printf("\n\t\t\t\t\t SELECT : ");
		if(scanf("%d", &menu) != True){//입력 데이터가 int형이 아닐 경우
        	int buffer;//버퍼 비워주기 강제종료키, 개행문자 남아있을거 대비
			while((buffer = getchar()) != '\n' && buffer != EOF);
        }
		if(menu < 1 || menu > 4)
		{
			continue;
		}
		else
		{
			return menu;
		}
	}
	return 0;
}


//모든 운영체제 호환
/// 테트리스 게임 메인 함수
/// 메뉴를 표시하고 사용자의 선택에 따라 게임을 시작하거나 결과를 검색하거나 종료합니다.
/// @param  
/// @return 
int main(void)
{
	#ifdef _WIN32
    // Windows에서만 콘솔 입출력 코드 페이지를 UTF-8로 설정
    // 특수문자가 인코딩 방식이 달라서 제대로 안나옴
    SetConsoleOutputCP(CP_UTF8);//윈도우의 인코딩 방식을 utf8로 맞춰줌
	#endif
	
	int menu = 1;

	while(menu)
	{
		menu = display_menu();

		if(menu == 1)
		{
			game = GAME_START;
			menu = game_start();
		}
		else if(menu == 2)
		{
			search_result();
		}
		else if(menu == 3)
		{
			print_result();
		}
		else if(menu == 4)
		{
			exit(0);
		}
	}

	return 0;
}