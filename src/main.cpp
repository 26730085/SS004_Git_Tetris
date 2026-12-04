#include <iostream>

// ===== Đọc phím đa nền tảng =====
// coPhimNhan(): trả về true nếu đang có phím chờ đọc (không chặn).
// docPhim():    đọc 1 phím (1 byte) đã nhấn.
// batCheDoRaw(): chuẩn bị terminal để đọc phím ngay, gọi 1 lần đầu main().
#ifdef _WIN32
#include <conio.h>

// Windows: console đã đọc phím ngay, không cần làm gì.
void batCheDoRaw(){}
bool coPhimNhan(){ return _kbhit() != 0; }
char docPhim(){ return (char)_getch(); }

#else
#include <cstdlib>
#include <termios.h>
#include <unistd.h>
#include <sys/select.h>

static struct termios termiosCu; // cài đặt terminal ban đầu
static bool daLuuTermios = false;

// Trả terminal về như cũ (có lại ECHO, chờ Enter...).
void khoiPhucTerminal(){
    if (daLuuTermios) tcsetattr(STDIN_FILENO, TCSANOW, &termiosCu);
}
// Linux/macOS: tắt ICANON (không chờ Enter) và ECHO (không in phím ra màn hình).
// Đăng ký khoiPhucTerminal() bằng atexit() để terminal được trả lại
// cả khi thoát game bằng phím q (return từ main) hay exit().
void batCheDoRaw(){
    if (tcgetattr(STDIN_FILENO, &termiosCu) != 0) return; // không phải terminal
    daLuuTermios = true;
    atexit(khoiPhucTerminal);
    struct termios moi = termiosCu;
    moi.c_lflag &= ~(ICANON | ECHO);
    moi.c_cc[VMIN] = 1;
    moi.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &moi);
}
// Kiểm tra STDIN có dữ liệu chưa bằng select() với timeout 0 (không chặn).
bool coPhimNhan(){
    fd_set tap;
    FD_ZERO(&tap);
    FD_SET(STDIN_FILENO, &tap);
    struct timeval cho = {0, 0};
    return select(STDIN_FILENO + 1, &tap, NULL, NULL, &cho) > 0;
}
char docPhim(){
    char c = 0;
    if (read(STDIN_FILENO, &c, 1) != 1) return 0;
    return c;
}
#endif
// ===== Hết phần đọc phím =====

using namespace std;
#define H 20
#define W 15
char board[H][W] = {};

int x, y, b;
char blocks[][4][4] ={
        {{' ','I',' ',' '},
         {' ','I',' ',' '},
         {' ','I',' ',' '},
         {' ','I',' ',' '}},
        {{' ','I',' ',' '},
         {' ','I',' ',' '},
         {' ','I',' ',' '},
         {' ','I',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {'I','I','I','I'},
         {' ',' ',' ',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','T',' ',' '},
         {'T','T','T',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','S','S',' '},
         {'S','S',' ',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {'Z','Z',' ',' '},
         {' ','Z','Z',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {'J',' ',' ',' '},
         {'J','J','J',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ',' ','L',' '},
         {'L','L','L',' '},
         {' ',' ',' ',' '}}
};
bool canMove(int dx, int dy){
    for (int i = 0; i < 4; i++ )
        for (int j = 0; j < 4; j++ )
            if (blocks[b][i][j] != ' ') {
                int xt = x + j + dx;
                int yt = y + i + dy;
                if (xt < 1 || xt >= W-1 || yt >= H-1 ) return false;
                if (board[yt][xt] != ' ') return false;
            }
    return true;
}
void block2Board(){
    for (int i = 0; i < 4; i++ )
        for (int j = 0; j < 4; j++ )
            if (blocks[b][i][j] != ' ')
                board[y+i][x+j] = blocks[b][i][j];
}
void boardDelBlock(){
    for (int i = 0; i < 4; i++ )
        for (int j = 0; j < 4; j++ )
            if (blocks[b][i][j] != ' ')
                board[y+i][x+j] = ' ';
}
void initBoard(){
    for (int i = 0 ; i < H ; i++)
        for (int j = 0 ; j < W ; j++)
            if (i == 0 || i == H-1 || j ==0 || j == W-1) board[i][j] = '#';
            else board[i][j] = ' ';
}
void draw(){
    system("cls");

    for (int i = 0 ; i < H ; i++, cout<<endl)
        for (int j = 0 ; j < W ; j++) cout<<board[i][j];
}

int main()
{
    batCheDoRaw();
    srand(time(0));
    x = 5; y = 0; b = rand()%7;
    initBoard();
    while (1){
        boardDelBlock();
        // Đọc và xử lý hết các phím đang chờ trong nhịp này để bấm nhanh không bị mất phím.
        char c = 0;
        while (coPhimNhan()){
            c = docPhim();
            if (c == 'a' && canMove(-1,0)) x--;
            if (c == 'd' && canMove( 1,0)) x++;
            if (c == 'x' && canMove( 0,1)) y++;
            if (c == 'q') break;
        }
        if (c == 'q') break; // thoát vòng lặp game
        if (canMove(0,1)) y++;
        else{
            block2Board();
            // TODO: removeLine (Trương)
            x = 5; y = 0; b = rand()%7;
        }
        block2Board();
        draw();
        _sleep(500);
    }
    return 0;
}