// ================================================================
//   DATA STRUCTURE VISUALIZER - PREMIUM EDITION v2.0
//   Next-Level Console UI & Animations
//   Compatible with Dev-C++ / MinGW / TDM-GCC
// ================================================================
#include<iostream>
#include<windows.h>
#include<conio.h>
#include<cstdlib>
#include<ctime>
#include<cstdio>
#include<cstring>

using namespace std;

#define MAX_DS 10
#define MAX_SIZE 50
#define SW 100
#define SH 38

// ================================================================
//  CONSOLE ENGINE
// ================================================================
HANDLE hOut;

void gxy(int x, int y)
{
    COORD c;
    c.X = (SHORT)x;
    c.Y = (SHORT)y;
    SetConsoleCursorPosition(hOut, c);
}

void clr(int fg, int bg=0)
{
    SetConsoleTextAttribute(hOut, (bg << 4) | fg);
}

void hideCur()
{
    CONSOLE_CURSOR_INFO ci;
    ci.dwSize = 25;
    ci.bVisible = FALSE;
    SetConsoleCursorInfo(hOut, &ci);
}

void showCur()
{
    CONSOLE_CURSOR_INFO ci;
    ci.dwSize = 25;
    ci.bVisible = TRUE;
    SetConsoleCursorInfo(hOut, &ci);
}

void W(int ms) { Sleep(ms); }

void fillArea(int x, int y, int w, int h, int bg)
{
    clr(15, bg);
    for(int r = 0; r < h; r++)
    {
        gxy(x, y + r);
        for(int c = 0; c < w; c++) cout << ' ';
    }
    clr(7);
}

// ================================================================
//  BOX DRAWING (CP437)
// ================================================================
// Double: 201=+  205==  187=+  186=|  200=+  188=+  204=+  185=+
// Single: 218=+  196=-  191=+  179=|  192=+  217=+
// Blocks: 219=FULL  178=DARK  177=MED  176=LIGHT
// Arrows: 16=>  17=<  30=^  31=v
// Misc:   254=*  15=O  4=<>

void dbox(int x, int y, int w, int h, int fg)
{
    clr(fg);
    gxy(x, y);
    cout << (char)201;
    for(int i = 1; i < w-1; i++) cout << (char)205;
    cout << (char)187;

    for(int i = 1; i < h-1; i++)
    {
        gxy(x, y+i);
        cout << (char)186;
        for(int j = 1; j < w-1; j++) cout << ' ';
        cout << (char)186;
    }

    gxy(x, y+h-1);
    cout << (char)200;
    for(int i = 1; i < w-1; i++) cout << (char)205;
    cout << (char)188;
    clr(7);
}

void dboxAnim(int x, int y, int w, int h, int fg, int ms=2)
{
    clr(fg);
    gxy(x, y);
    cout << (char)201;
    for(int i = 1; i < w-1; i++) { cout << (char)205; W(ms); }
    cout << (char)187;

    for(int i = 1; i < h-1; i++)
    {
        gxy(x, y+i);
        cout << (char)186;
        gxy(x+w-1, y+i);
        cout << (char)186;
        W(ms*2);
    }

    gxy(x, y+h-1);
    cout << (char)200;
    for(int i = 1; i < w-1; i++) { cout << (char)205; W(ms); }
    cout << (char)188;
    clr(7);
}

void dboxMid(int x, int y, int w, int fg)
{
    clr(fg);
    gxy(x, y);
    cout << (char)204;
    for(int i = 1; i < w-1; i++) cout << (char)205;
    cout << (char)185;
    clr(7);
}

void sbox(int x, int y, int w, int h, int fg)
{
    clr(fg);
    gxy(x, y);
    cout << (char)218;
    for(int i = 1; i < w-1; i++) cout << (char)196;
    cout << (char)191;

    for(int i = 1; i < h-1; i++)
    {
        gxy(x, y+i);
        cout << (char)179;
        for(int j = 1; j < w-1; j++) cout << ' ';
        cout << (char)179;
    }

    gxy(x, y+h-1);
    cout << (char)192;
    for(int i = 1; i < w-1; i++) cout << (char)196;
    cout << (char)217;
    clr(7);
}

// ================================================================
//  TEXT EFFECTS
// ================================================================
void typeAt(int x, int y, const char* s, int fg, int spd=20)
{
    clr(fg);
    for(int i = 0; s[i]; i++)
    {
        gxy(x+i, y);
        cout << s[i];
        if(spd > 0) W(spd);
    }
    clr(7);
}

void centerPut(int y, const char* s, int fg)
{
    int len = strlen(s);
    int x = (SW - len) / 2;
    gxy(x, y);
    clr(fg);
    cout << s;
    clr(7);
}

void blinkText(int x, int y, const char* s, int fg1, int fg2, int times=4, int ms=350)
{
    for(int i = 0; i < times; i++)
    {
        gxy(x, y); clr(fg1); cout << s; W(ms);
        gxy(x, y); clr(fg2); cout << s; W(ms);
    }
    gxy(x, y); clr(fg1); cout << s;
    clr(7);
}

// ================================================================
//  LOADING & TRANSITIONS
// ================================================================
void progressBar(int x, int y, int w, int fg, int totalMs)
{
    int gradColors[] = {1, 9, 3, 11, 2, 10, 14, 6};
    int step = totalMs / w;

    clr(8);
    gxy(x, y);
    cout << (char)218;
    for(int i = 0; i < w; i++) cout << (char)176;
    cout << (char)191;

    for(int i = 0; i < w; i++)
    {
        gxy(x + 1 + i, y);
        int ci = (i * 8) / w;
        if(ci > 7) ci = 7;
        clr(gradColors[ci]);
        cout << (char)219;

        // percentage
        char pct[10];
        sprintf(pct, " %d%% ", (i+1)*100/w);
        gxy(x + w/2 - 2, y+1);
        clr(15);
        cout << pct;

        W(step);
    }
    clr(7);
}

void wipeScreen(int spd=5)
{
    for(int x = 0; x < SW; x += 2)
    {
        clr(0, 0);
        for(int y = 0; y < SH; y++)
        {
            gxy(x, y);
            cout << "  ";
        }
        W(spd);
    }
    system("cls");
    clr(7);
}

void sweepIn(int fg, int spd=4)
{
    for(int y = 0; y < SH; y++)
    {
        gxy(0, y);
        clr(fg);
        for(int x = 0; x < SW; x++) cout << (char)177;
        W(spd);
        gxy(0, y);
        clr(0, 0);
        for(int x = 0; x < SW; x++) cout << ' ';
    }
    system("cls");
    clr(7);
}

// ================================================================
//  SOUND EFFECTS
// ================================================================
void sfxBoot()    { Beep(400,60); Beep(500,60); Beep(600,60); Beep(800,100); }
void sfxClick()   { Beep(600,40); }
void sfxSuccess() { Beep(700,80); Beep(900,80); Beep(1100,120); }
void sfxPop()     { Beep(800,50); }
void sfxError()   { Beep(300,150); }

// ================================================================
//  PARTICLE BURST
// ================================================================
void particles(int cx, int cy, int count)
{
    const char sparks[] = "*+.ox";
    int cols[] = {14, 15, 11, 13, 10, 12, 9};

    for(int f = 0; f < count; f++)
    {
        int px = cx + (rand() % 9) - 4;
        int py = cy + (rand() % 5) - 2;

        if(px >= 1 && px < SW-1 && py >= 1 && py < SH-1)
        {
            gxy(px, py);
            clr(cols[rand() % 7]);
            cout << sparks[rand() % 5];
        }
        W(30);

        if(px >= 1 && px < SW-1 && py >= 1 && py < SH-1)
        {
            gxy(px, py);
            clr(0);
            cout << ' ';
        }
    }
    clr(7);
}

// ================================================================
//  NOTIFICATION POPUP
// ================================================================
void notify(const char* title, const char* msg, int fg)
{
    int mlen = strlen(msg);
    int tlen = strlen(title);
    int bw = mlen + 8;
    if(tlen + 8 > bw) bw = tlen + 8;
    if(bw < 30) bw = 30;
    if(bw > SW - 10) bw = SW - 10;

    int bx = (SW - bw) / 2;
    int by = SH / 2 - 3;

    fillArea(bx, by, bw, 7, 0);
    dboxAnim(bx, by, bw, 7, fg, 1);

    gxy(bx + (bw - tlen) / 2, by + 2);
    clr(fg);
    cout << title;

    gxy(bx + (bw - mlen) / 2, by + 4);
    clr(15);
    cout << msg;

    sfxSuccess();
    W(900);
    clr(7);
}

void notifyErr(const char* msg)
{
    int mlen = strlen(msg);
    int bw = mlen + 8;
    if(bw < 30) bw = 30;

    int bx = (SW - bw) / 2;
    int by = SH / 2 - 2;

    fillArea(bx, by, bw, 5, 0);
    dbox(bx, by, bw, 5, 12);

    gxy(bx + 3, by + 1);
    clr(12);
    cout << "!! ERROR !!";

    gxy(bx + (bw - mlen) / 2, by + 3);
    clr(15);
    cout << msg;

    sfxError();
    W(1200);
    clr(7);
}

// ================================================================
//  HEADER & FOOTER BARS
// ================================================================
void topBar(const char* title, int theme)
{
    fillArea(0, 0, SW, 3, theme);
    gxy(3, 1);
    clr(14, theme);
    cout << (char)4 << "  DS VISUALIZER";
    int tlen = strlen(title);
    gxy((SW - tlen) / 2, 1);
    clr(15, theme);
    cout << title;
    gxy(SW - 18, 1);
    clr(7, theme);
    cout << "Premium v2.0";
    clr(7);
}

void botBar(const char* msg, int theme)
{
    fillArea(0, SH - 2, SW, 2, 8);
    gxy(3, SH - 2);
    clr(14, 8);
    cout << (char)16 << " " << msg;
    clr(7);
}

// ================================================================
//  MENU ITEM DRAWING
// ================================================================
void drawMenuItem(int x, int y, int num, const char* label, const char* icon, int theme, int selected)
{
    if(selected)
    {
        fillArea(x, y, 70, 3, theme);
        sbox(x, y, 70, 3, 15);

        gxy(x + 3, y + 1);
        clr(14, theme);
        cout << icon;

        gxy(x + 7, y + 1);
        clr(15, theme);
        cout << "[" << num << "]";

        gxy(x + 12, y + 1);
        clr(15, theme);
        cout << label;

        gxy(x + 66, y + 1);
        clr(14, theme);
        cout << (char)16;
    }
    else
    {
        fillArea(x, y, 70, 3, 0);
        sbox(x, y, 70, 3, 8);

        gxy(x + 3, y + 1);
        clr(8);
        cout << icon;

        gxy(x + 7, y + 1);
        clr(8);
        cout << "[" << num << "]";

        gxy(x + 12, y + 1);
        clr(7);
        cout << label;
    }
    clr(7);
}

// ================================================================
//  STARTUP ANIMATION
// ================================================================
void startupScreen()
{
    SetConsoleOutputCP(437);
    system("mode con cols=100 lines=38");
    system("title DATA STRUCTURE VISUALIZER - PREMIUM EDITION");
    hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    srand(time(0));
    system("cls");
    hideCur();

    // Matrix rain effect
    int cols[50];
    for(int i = 0; i < 50; i++) cols[i] = 0;

    for(int frame = 0; frame < 40; frame++)
    {
        for(int x = 0; x < SW; x += 2)
        {
            if(rand() % 4 == 0)
            {
                int cy = cols[x/2] % SH;
                gxy(x, cy);
                clr(10);
                cout << (char)(rand() % 26 + 65);

                if(cols[x/2] > 0)
                {
                    int py = (cols[x/2] - 1) % SH;
                    gxy(x, py);
                    clr(2);
                    cout << (char)(rand() % 26 + 65);
                }

                if(cols[x/2] > 2)
                {
                    int py = (cols[x/2] - 3) % SH;
                    gxy(x, py);
                    clr(0);
                    cout << ' ';
                }

                cols[x/2]++;
            }
        }
        W(25);
    }

    W(200);
    system("cls");

    // Outer frame animation
    dboxAnim(0, 0, SW, SH, 14, 1);

    // Decorative corners
    clr(6);
    gxy(2, 2);
    for(int i = 0; i < SW-4; i++) cout << (char)205;
    gxy(2, SH-3);
    for(int i = 0; i < SW-4; i++) cout << (char)205;

    clr(14);
    gxy(2, 2);   cout << (char)4;
    gxy(SW-3, 2); cout << (char)4;
    gxy(2, SH-3); cout << (char)4;
    gxy(SW-3, SH-3); cout << (char)4;

    W(100);

    // ASCII Art Title - Line by Line
    const char* t[] = {
        " ____        _          ____  _                   _                   ",
        "|  _ \\  __ _| |_ __ _  / ___|| |_ _ __ _   _  ___| |_ _   _ _ __ ___ ",
        "| | | |/ _` | __/ _` | \\___ \\| __| '__| | | |/ __| __| | | | '__/ _ \\",
        "| |_| | (_| | || (_| |  ___) | |_| |  | |_| | (__| |_| |_| | | |  __/",
        "|____/ \\__,_|\\__\\__,_| |____/ \\__|_|   \\__,_|\\___|\\__|\\__,_|_|  \\___|"
    };

    int tColors[] = {9, 11, 3, 11, 9};

    for(int i = 0; i < 5; i++)
    {
        gxy(13, 5 + i);
        clr(tColors[i]);
        cout << t[i];
        W(80);
    }

    W(200);

    // Subtitle lines
    const char* sub[] = {
        " __     ___                 _ _              ",
        " \\ \\   / (_)___ _   _  __ _| (_)_______ _ __ ",
        "  \\ \\ / /| / __| | | |/ _` | | |_  / _ \\ '__|",
        "   \\ V / | \\__ \\ |_| | (_| | | |/ /  __/ |   ",
        "    \\_/  |_|___/\\__,_|\\__,_|_|_/___\\___|_|   "
    };

    int sColors[] = {13, 5, 13, 5, 13};

    for(int i = 0; i < 5; i++)
    {
        gxy(25, 11 + i);
        clr(sColors[i]);
        cout << sub[i];
        W(80);
    }

    W(300);

    // Tagline
    centerPut(18, "P  R  E  M  I  U  M     E  D  I  T  I  O  N", 14);
    W(200);

    char ver[60];
    sprintf(ver, "%c v2.0 - Animated Console Visualization %c", (char)16, (char)17);
    centerPut(20, ver, 8);

    // Loading bar
    W(200);
    progressBar(18, 23, 62, 11, 2500);

    sfxBoot();

    W(300);
    centerPut(26, "All systems initialized!", 10);

    // Blinking prompt
    blinkText(30, 29, "[ Press any key to begin ]", 14, 6, 5, 350);

    getch();
    sfxClick();
    wipeScreen(3);
}

// ================================================================
//  ENHANCED VISUALIZATION ENGINE
// ================================================================
void visual(int data[MAX_DS][MAX_SIZE], int size[MAX_DS], int count, const char name[])
{
    system("cls");
    hideCur();

    // Title bar
    char titleBuf[80];
    sprintf(titleBuf, "  %c VISUALIZATION : %s  ", (char)15, name);
    topBar(titleBuf, 1);

    // Content frame
    dbox(2, 3, SW-4, SH-6, 11);
    dboxMid(2, 5, SW-4, 11);

    char subTitle[60];
    sprintf(subTitle, " %s - Animated Bar Chart ", name);
    centerPut(4, subTitle, 14);

    int yPos = 7;
    int maxBarWidth = SW - 30;

    // Find max value for scaling
    int maxVal = 1;
    for(int i = 0; i < count; i++)
        for(int j = 0; j < size[i]; j++)
            if(data[i][j] > maxVal) maxVal = data[i][j];

    int gradColors[] = {1, 9, 3, 11, 2, 10, 14, 6, 12, 13};

    for(int i = 0; i < count && yPos < SH - 7; i++)
    {
        // DS header with background
        char hdr[40];
        sprintf(hdr, " %s #%d ", name, i);

        gxy(5, yPos);
        clr(0, 11);
        cout << hdr;
        clr(7);
        yPos++;

        for(int j = 0; j < size[i] && yPos < SH - 5; j++)
        {
            // Index
            char idx[10];
            sprintf(idx, "[%2d]", j);
            gxy(5, yPos);
            clr(8);
            cout << idx;

            // Value
            char val[10];
            sprintf(val, "%4d", data[i][j]);
            gxy(10, yPos);
            clr(15);
            cout << val;

            // Animated gradient bar
            int barLen = 0;
            if(maxVal > 0)
                barLen = (data[i][j] * (maxBarWidth - 5)) / maxVal;
            if(barLen < 1 && data[i][j] > 0) barLen = 1;

            for(int k = 0; k < barLen; k++)
            {
                gxy(16 + k, yPos);
                int ci = (barLen > 1) ? (k * 10) / barLen : 0;
                if(ci > 9) ci = 9;
                clr(gradColors[ci]);
                cout << (char)219; // Full block

                W(3);
            }

            // Arrow cap
            if(barLen > 0)
            {
                gxy(16 + barLen, yPos);
                clr(15);
                cout << (char)16;
            }

            // Value at end
            gxy(18 + barLen, yPos);
            clr(14);
            cout << data[i][j];

            yPos++;
        }

        // Separator
        gxy(5, yPos);
        clr(8);
        for(int s = 0; s < SW - 12; s++) cout << (char)196;
        yPos++;
    }

    if(count == 0)
    {
        centerPut(SH / 2, "No data to visualize. Create some first!", 8);
    }

    // Footer
    fillArea(2, SH - 3, SW - 4, 1, 0);
    centerPut(SH - 3, "[ Press any key to continue ]", 14);

    getch();
    clr(7);
}

// ================================================================
//  THEMED MENU SCREEN
// ================================================================
void drawMenuScreen(const char* title, const char* opts[], const char* icons[], int optCount, int theme, int &choice)
{
    system("cls");
    hideCur();

    topBar(title, theme);
    dbox(5, 4, SW - 10, optCount * 3 + 10, theme);
    dboxMid(5, 6, SW - 10, theme);

    char ttl[60];
    sprintf(ttl, " %c  %s  %c ", (char)4, title, (char)4);
    centerPut(5, ttl, 14);

    // Decorative line
    gxy(8, 8);
    clr(8);
    for(int i = 0; i < SW - 18; i++) cout << (char)196;

    int menuY = 9;
    int sel = 0;

    // Draw all items
    for(int i = 0; i < optCount; i++)
        drawMenuItem(12, menuY + i * 3, i + 1, opts[i], icons[i], theme, (i == sel));

    // Navigation hint
    gxy(12, menuY + optCount * 3 + 1);
    clr(8);
    cout << "UP/DOWN arrows | ENTER select | Number key";

    while(true)
    {
        int k = getch();

        if(k == 0 || k == 224)
        {
            k = getch();
            int prev = sel;

            if(k == 72 && sel > 0) sel--;          // UP
            if(k == 80 && sel < optCount-1) sel++;  // DOWN

            if(prev != sel)
            {
                sfxClick();
                drawMenuItem(12, menuY + prev * 3, prev + 1, opts[prev], icons[prev], theme, 0);
                drawMenuItem(12, menuY + sel * 3, sel + 1, opts[sel], icons[sel], theme, 1);
            }
        }
        else if(k == 13)  // ENTER
        {
            sfxPop();
            choice = sel + 1;
            return;
        }
        else if(k == 27)  // ESC
        {
            choice = optCount;  // Last option = Back
            return;
        }
        else if(k >= '1' && k <= '9')
        {
            int idx = k - '1';
            if(idx < optCount)
            {
                sfxPop();
                int prev = sel;
                sel = idx;
                drawMenuItem(12, menuY + prev * 3, prev + 1, opts[prev], icons[prev], theme, 0);
                drawMenuItem(12, menuY + sel * 3, sel + 1, opts[sel], icons[sel], theme, 1);
                W(150);
                choice = sel + 1;
                return;
            }
        }
    }
}

// ================================================================
//  INPUT PROMPT (themed)
// ================================================================
int getInput(const char* prompt, int theme)
{
    int val;
    gxy(8, SH - 5);
    clr(8);
    for(int i = 0; i < SW - 16; i++) cout << ' ';

    sbox(8, SH - 6, SW - 16, 3, theme);
    gxy(10, SH - 5);
    clr(theme);
    cout << (char)16 << " " << prompt;
    clr(15);
    showCur();
    cin >> val;
    hideCur();
    clr(7);
    return val;
}

// ================================================================
//  DISPLAY AREA  (for inline display of DS contents)
// ================================================================
void displayDS(const char* title, int theme)
{
    system("cls");
    hideCur();
    topBar(title, theme);
    dbox(3, 3, SW - 6, SH - 7, theme);
    dboxMid(3, 5, SW - 6, theme);

    char ttl[60];
    sprintf(ttl, " %s ", title);
    centerPut(4, ttl, 14);
}

void displayFooter()
{
    fillArea(3, SH - 4, SW - 6, 1, 0);
    centerPut(SH - 4, "[ Press any key to continue ]", 14);
    getch();
}

// ================================================================
//                        ARRAY
// ================================================================
int arr[MAX_DS][MAX_SIZE];
int arrSize[MAX_DS];
int arrCount = 0;

void arrayMenu(int id)
{
    int ch, val, pos;

    while(1)
    {
        const char* opts[] = {"Add Element", "Delete by Position", "Display Array", "Back"};
        const char* icons[] = {"+", "-", "*", "<"};
        char title[40];
        sprintf(title, "ARRAY #%d OPERATIONS", id);

        drawMenuScreen(title, opts, icons, 4, 3, ch);

        if(ch == 4) break;

        if(ch == 1)
        {
            if(arrSize[id] >= MAX_SIZE)
            {
                notifyErr("Array is full! Maximum size reached.");
                continue;
            }

            val = getInput("Enter value to add: ", 11);
            arr[id][arrSize[id]] = val;
            arrSize[id]++;

            char msg[40];
            sprintf(msg, "Value %d added at index %d", val, arrSize[id]-1);
            notify("ELEMENT ADDED", msg, 10);
        }

        if(ch == 2)
        {
            if(arrSize[id] <= 0)
            {
                notifyErr("Array is empty! Nothing to delete.");
                continue;
            }

            pos = getInput("Enter position to delete (0-based): ", 12);

            if(pos < 0 || pos >= arrSize[id])
            {
                notifyErr("Invalid position!");
                continue;
            }

            int removed = arr[id][pos];
            for(int i = pos; i < arrSize[id]-1; i++)
                arr[id][i] = arr[id][i+1];
            arrSize[id]--;

            char msg[40];
            sprintf(msg, "Value %d removed from position %d", removed, pos);
            notify("ELEMENT DELETED", msg, 12);
        }

        if(ch == 3)
        {
            char dtitle[40];
            sprintf(dtitle, "ARRAY #%d CONTENTS", id);
            displayDS(dtitle, 3);

            if(arrSize[id] == 0)
            {
                centerPut(SH / 2, "[ Array is empty ]", 8);
            }
            else
            {
                gxy(8, 7);
                clr(8);
                cout << "Index";
                gxy(16, 7);
                cout << "Value";
                gxy(26, 7);
                cout << "Visual";

                clr(8);
                gxy(8, 8);
                for(int i = 0; i < 70; i++) cout << (char)196;

                int gradC[] = {1, 9, 3, 11, 2, 10, 14};
                int maxV = 1;
                for(int i = 0; i < arrSize[id]; i++)
                    if(arr[id][i] > maxV) maxV = arr[id][i];

                for(int i = 0; i < arrSize[id] && 9+i < SH-5; i++)
                {
                    gxy(8, 9 + i);
                    clr(8);
                    printf("[%2d]", i);

                    gxy(16, 9 + i);
                    clr(15);
                    printf("%4d", arr[id][i]);

                    gxy(22, 9 + i);
                    clr(11);
                    cout << (char)179 << " ";

                    int barLen = (maxV > 0) ? (arr[id][i] * 50) / maxV : 0;
                    if(barLen < 1 && arr[id][i] > 0) barLen = 1;

                    for(int k = 0; k < barLen; k++)
                    {
                        int ci = (barLen > 1) ? (k * 7) / barLen : 0;
                        if(ci > 6) ci = 6;
                        clr(gradC[ci]);
                        cout << (char)219;
                        W(5);
                    }

                    if(barLen > 0)
                    {
                        clr(15);
                        cout << (char)16;
                    }
                }
            }

            displayFooter();
        }
    }
}

void arrayMain()
{
    int ch, id;

    while(1)
    {
        const char* opts[] = {"Create New Array", "Select Array", "Visualize All Arrays", "Back to Main"};
        const char* icons[] = {"+", ">", "*", "<"};

        drawMenuScreen("ARRAY MANAGER", opts, icons, 4, 3, ch);

        if(ch == 4) break;

        if(ch == 1)
        {
            if(arrCount >= MAX_DS)
            {
                notifyErr("Maximum arrays reached!");
                continue;
            }

            arrSize[arrCount] = 0;
            arrCount++;

            char msg[40];
            sprintf(msg, "Array #%d created successfully!", arrCount-1);
            notify("ARRAY CREATED", msg, 10);
            particles(SW/2, SH/2, 12);
        }

        if(ch == 2)
        {
            if(arrCount == 0)
            {
                notifyErr("No arrays exist! Create one first.");
                continue;
            }

            id = getInput("Enter Array ID: ", 11);

            if(id >= 0 && id < arrCount)
                arrayMenu(id);
            else
                notifyErr("Invalid Array ID!");
        }

        if(ch == 3)
            visual(arr, arrSize, arrCount, "ARRAY");
    }
}

// ================================================================
//                        STACK
// ================================================================
int stackDS[MAX_DS][MAX_SIZE];
int stackSize[MAX_DS];
int stackCount = 0;

void stackMenu(int id)
{
    int ch, val;

    while(1)
    {
        const char* opts[] = {"Push Element", "Pop Element", "Display Stack", "Back"};
        const char* icons[] = {"^", "v", "*", "<"};
        char title[40];
        sprintf(title, "STACK #%d OPERATIONS", id);

        drawMenuScreen(title, opts, icons, 4, 2, ch);

        if(ch == 4) break;

        if(ch == 1)
        {
            if(stackSize[id] >= MAX_SIZE)
            {
                notifyErr("Stack overflow! Maximum size reached.");
                continue;
            }

            val = getInput("Enter value to push: ", 10);
            stackDS[id][stackSize[id]] = val;
            stackSize[id]++;

            char msg[40];
            sprintf(msg, "Value %d pushed onto stack", val);
            notify("PUSHED", msg, 10);
        }

        if(ch == 2)
        {
            if(stackSize[id] > 0)
            {
                int popped = stackDS[id][stackSize[id]-1];
                stackSize[id]--;

                char msg[40];
                sprintf(msg, "Value %d popped from stack", popped);
                notify("POPPED", msg, 14);
            }
            else
            {
                notifyErr("Stack underflow! Stack is empty.");
            }
        }

        if(ch == 3)
        {
            char dtitle[40];
            sprintf(dtitle, "STACK #%d CONTENTS (Top to Bottom)", id);
            displayDS(dtitle, 2);

            if(stackSize[id] == 0)
            {
                centerPut(SH / 2, "[ Stack is empty ]", 8);
            }
            else
            {
                int maxV = 1;
                for(int i = 0; i < stackSize[id]; i++)
                    if(stackDS[id][i] > maxV) maxV = stackDS[id][i];

                gxy(30, 7);
                clr(14);
                cout << "=== TOP ===";

                gxy(30, 8);
                clr(8);
                for(int i = 0; i < 30; i++) cout << (char)205;

                for(int i = stackSize[id]-1; i >= 0 && (stackSize[id]-1-i)+9 < SH-5; i--)
                {
                    int row = 9 + (stackSize[id] - 1 - i);

                    gxy(20, row);
                    clr(2);
                    cout << (char)186;

                    // Value block
                    int barLen = (maxV > 0) ? (stackDS[id][i] * 25) / maxV : 0;
                    if(barLen < 1 && stackDS[id][i] > 0) barLen = 1;

                    int pad = (25 - barLen) / 2;
                    gxy(21 + pad, row);

                    int gc[] = {2, 10, 14, 6};
                    for(int k = 0; k < barLen; k++)
                    {
                        clr(gc[k % 4]);
                        cout << (char)219;
                        W(8);
                    }

                    gxy(48, row);
                    clr(2);
                    cout << (char)186;

                    gxy(50, row);
                    clr(15);
                    printf("  %d", stackDS[id][i]);

                    if(i == stackSize[id]-1)
                    {
                        gxy(60, row);
                        clr(14);
                        cout << "<-- TOP";
                    }
                }

                int bottomRow = 9 + stackSize[id];
                if(bottomRow < SH - 5)
                {
                    gxy(20, bottomRow);
                    clr(2);
                    for(int i = 0; i < 29; i++) cout << (char)205;

                    gxy(30, bottomRow + 1);
                    clr(14);
                    cout << "=== BOTTOM ===";
                }
            }

            displayFooter();
        }
    }
}

void stackMain()
{
    int ch, id;

    while(1)
    {
        const char* opts[] = {"Create New Stack", "Select Stack", "Visualize All Stacks", "Back to Main"};
        const char* icons[] = {"+", ">", "*", "<"};

        drawMenuScreen("STACK MANAGER", opts, icons, 4, 2, ch);

        if(ch == 4) break;

        if(ch == 1)
        {
            if(stackCount >= MAX_DS)
            {
                notifyErr("Maximum stacks reached!");
                continue;
            }

            stackSize[stackCount] = 0;
            stackCount++;

            char msg[40];
            sprintf(msg, "Stack #%d created!", stackCount-1);
            notify("STACK CREATED", msg, 10);
            particles(SW/2, SH/2, 12);
        }

        if(ch == 2)
        {
            if(stackCount == 0)
            {
                notifyErr("No stacks exist! Create one first.");
                continue;
            }

            id = getInput("Enter Stack ID: ", 10);

            if(id >= 0 && id < stackCount)
                stackMenu(id);
            else
                notifyErr("Invalid Stack ID!");
        }

        if(ch == 3)
            visual(stackDS, stackSize, stackCount, "STACK");
    }
}

// ================================================================
//                        QUEUE
// ================================================================
int queueDS[MAX_DS][MAX_SIZE];
int qSize[MAX_DS];
int queueCount = 0;

void queueMenu(int id)
{
    int ch, val;

    while(1)
    {
        const char* opts[] = {"Enqueue Element", "Dequeue Element", "Display Queue", "Back"};
        const char* icons[] = {">", "<", "*", "<"};
        char title[40];
        sprintf(title, "QUEUE #%d OPERATIONS", id);

        drawMenuScreen(title, opts, icons, 4, 5, ch);

        if(ch == 4) break;

        if(ch == 1)
        {
            if(qSize[id] >= MAX_SIZE)
            {
                notifyErr("Queue is full!");
                continue;
            }

            val = getInput("Enter value to enqueue: ", 13);
            queueDS[id][qSize[id]] = val;
            qSize[id]++;

            char msg[40];
            sprintf(msg, "Value %d enqueued at rear", val);
            notify("ENQUEUED", msg, 10);
        }

        if(ch == 2)
        {
            if(qSize[id] > 0)
            {
                int removed = queueDS[id][0];
                for(int i = 0; i < qSize[id]-1; i++)
                    queueDS[id][i] = queueDS[id][i+1];
                qSize[id]--;

                char msg[40];
                sprintf(msg, "Value %d dequeued from front", removed);
                notify("DEQUEUED", msg, 13);
            }
            else
            {
                notifyErr("Queue is empty!");
            }
        }

        if(ch == 3)
        {
            char dtitle[40];
            sprintf(dtitle, "QUEUE #%d CONTENTS", id);
            displayDS(dtitle, 5);

            if(qSize[id] == 0)
            {
                centerPut(SH / 2, "[ Queue is empty ]", 8);
            }
            else
            {
                gxy(8, 7);
                clr(14);
                cout << "FRONT";
                gxy(8 + qSize[id] * 8, 7);
                cout << "REAR";

                gxy(8, 8);
                clr(8);
                for(int i = 0; i < qSize[id] * 8 + 4; i++) cout << (char)205;

                for(int i = 0; i < qSize[id] && 8 + i * 8 < SW - 15; i++)
                {
                    int bx = 8 + i * 8;
                    sbox(bx, 9, 7, 3, 13);

                    gxy(bx + 2, 10);
                    clr(15);
                    printf("%3d", queueDS[id][i]);

                    if(i < qSize[id] - 1)
                    {
                        gxy(bx + 7, 10);
                        clr(14);
                        cout << (char)16;
                    }

                    W(50);
                }

                // Arrow markers
                gxy(10, 12);
                clr(10);
                cout << "^";
                gxy(8, 13);
                cout << "FRONT";

                if(qSize[id] > 1)
                {
                    gxy(8 + (qSize[id]-1) * 8 + 2, 12);
                    clr(12);
                    cout << "^";
                    gxy(8 + (qSize[id]-1) * 8, 13);
                    cout << "REAR";
                }
            }

            displayFooter();
        }
    }
}

void queueMain()
{
    int ch, id;

    while(1)
    {
        const char* opts[] = {"Create New Queue", "Select Queue", "Visualize All Queues", "Back to Main"};
        const char* icons[] = {"+", ">", "*", "<"};

        drawMenuScreen("QUEUE MANAGER", opts, icons, 4, 5, ch);

        if(ch == 4) break;

        if(ch == 1)
        {
            if(queueCount >= MAX_DS)
            {
                notifyErr("Maximum queues reached!");
                continue;
            }

            qSize[queueCount] = 0;
            queueCount++;

            char msg[40];
            sprintf(msg, "Queue #%d created!", queueCount-1);
            notify("QUEUE CREATED", msg, 10);
            particles(SW/2, SH/2, 12);
        }

        if(ch == 2)
        {
            if(queueCount == 0)
            {
                notifyErr("No queues exist! Create one first.");
                continue;
            }

            id = getInput("Enter Queue ID: ", 13);

            if(id >= 0 && id < queueCount)
                queueMenu(id);
            else
                notifyErr("Invalid Queue ID!");
        }

        if(ch == 3)
            visual(queueDS, qSize, queueCount, "QUEUE");
    }
}

// ================================================================
//                        SET
// ================================================================
int setDS[MAX_DS][MAX_SIZE];
int setSize[MAX_DS];
int setCount = 0;

int exists(int s[], int size, int val)
{
    for(int i = 0; i < size; i++)
        if(s[i] == val)
            return 1;
    return 0;
}

void setMenu(int id)
{
    int ch, val;

    while(1)
    {
        const char* opts[] = {"Add Element (unique)", "Delete Element", "Display Set", "Back"};
        const char* icons[] = {"+", "-", "*", "<"};
        char title[40];
        sprintf(title, "SET #%d OPERATIONS", id);

        drawMenuScreen(title, opts, icons, 4, 6, ch);

        if(ch == 4) break;

        if(ch == 1)
        {
            val = getInput("Enter value to add: ", 14);

            if(!exists(setDS[id], setSize[id], val))
            {
                setDS[id][setSize[id]] = val;
                setSize[id]++;

                char msg[40];
                sprintf(msg, "Value %d added to set", val);
                notify("ADDED", msg, 10);
            }
            else
            {
                notifyErr("Value already exists in set! (Duplicates not allowed)");
            }
        }

        if(ch == 2)
        {
            if(setSize[id] <= 0)
            {
                notifyErr("Set is empty!");
                continue;
            }

            val = getInput("Enter value to delete: ", 12);

            int found = 0;
            for(int i = 0; i < setSize[id]; i++)
            {
                if(setDS[id][i] == val)
                {
                    setDS[id][i] = setDS[id][setSize[id]-1];
                    setSize[id]--;
                    found = 1;
                    break;
                }
            }

            if(found)
            {
                char msg[40];
                sprintf(msg, "Value %d removed from set", val);
                notify("REMOVED", msg, 14);
            }
            else
            {
                notifyErr("Value not found in set!");
            }
        }

        if(ch == 3)
        {
            char dtitle[40];
            sprintf(dtitle, "SET #%d CONTENTS", id);
            displayDS(dtitle, 6);

            if(setSize[id] == 0)
            {
                centerPut(SH / 2, "[ Set is empty ]", 8);
            }
            else
            {
                gxy(15, 7);
                clr(14);
                cout << "{ ";

                for(int i = 0; i < setSize[id]; i++)
                {
                    int gc[] = {11, 13, 10, 14, 9, 12};
                    clr(gc[i % 6]);
                    cout << setDS[id][i];

                    if(i < setSize[id] - 1)
                    {
                        clr(8);
                        cout << " , ";
                    }

                    W(40);
                }

                clr(14);
                cout << " }";

                gxy(15, 9);
                clr(8);
                printf("Size: %d elements", setSize[id]);

                // Bar visualization below
                gxy(8, 11);
                clr(8);
                for(int i = 0; i < 70; i++) cout << (char)196;

                int maxV = 1;
                for(int i = 0; i < setSize[id]; i++)
                    if(setDS[id][i] > maxV) maxV = setDS[id][i];

                for(int i = 0; i < setSize[id] && 12 + i < SH - 5; i++)
                {
                    gxy(8, 12 + i);
                    clr(14);
                    printf("%4d ", setDS[id][i]);
                    clr(6);
                    cout << (char)179 << " ";

                    int barLen = (maxV > 0) ? (setDS[id][i] * 55) / maxV : 0;
                    if(barLen < 1 && setDS[id][i] > 0) barLen = 1;

                    int gc[] = {6, 14, 6, 14, 6, 14, 6};
                    for(int k = 0; k < barLen; k++)
                    {
                        clr(gc[k % 7]);
                        cout << (char)219;
                        W(3);
                    }
                }
            }

            displayFooter();
        }
    }
}

void setMain()
{
    int ch, id;

    while(1)
    {
        const char* opts[] = {"Create New Set", "Select Set", "Visualize All Sets", "Back to Main"};
        const char* icons[] = {"+", ">", "*", "<"};

        drawMenuScreen("SET MANAGER", opts, icons, 4, 6, ch);

        if(ch == 4) break;

        if(ch == 1)
        {
            if(setCount >= MAX_DS)
            {
                notifyErr("Maximum sets reached!");
                continue;
            }

            setSize[setCount] = 0;
            setCount++;

            char msg[40];
            sprintf(msg, "Set #%d created!", setCount-1);
            notify("SET CREATED", msg, 10);
            particles(SW/2, SH/2, 12);
        }

        if(ch == 2)
        {
            if(setCount == 0)
            {
                notifyErr("No sets exist! Create one first.");
                continue;
            }

            id = getInput("Enter Set ID: ", 14);

            if(id >= 0 && id < setCount)
                setMenu(id);
            else
                notifyErr("Invalid Set ID!");
        }

        if(ch == 3)
            visual(setDS, setSize, setCount, "SET");
    }
}

// ================================================================
//                      LINKED LIST
// ================================================================
struct node
{
    int data;
    node* next;
};

node* lists[MAX_DS];
int listCount = 0;

void listToArray(int data[MAX_DS][MAX_SIZE], int size[])
{
    for(int i = 0; i < listCount; i++)
    {
        node* temp = lists[i];
        int j = 0;
        while(temp != NULL)
        {
            data[i][j] = temp->data;
            j++;
            temp = temp->next;
        }
        size[i] = j;
    }
}

void listMenu(int id)
{
    int ch, val;

    while(1)
    {
        const char* opts[] = {"Add Element (Head)", "Delete First", "Display List", "Back"};
        const char* icons[] = {"+", "-", "*", "<"};
        char title[40];
        sprintf(title, "LINKED LIST #%d", id);

        drawMenuScreen(title, opts, icons, 4, 1, ch);

        if(ch == 4) break;

        if(ch == 1)
        {
            val = getInput("Enter value to add: ", 9);
            node* n = new node;
            n->data = val;
            n->next = lists[id];
            lists[id] = n;

            char msg[40];
            sprintf(msg, "Node with value %d added at head", val);
            notify("NODE ADDED", msg, 10);
        }

        if(ch == 2)
        {
            if(lists[id] != NULL)
            {
                int removed = lists[id]->data;
                node* temp = lists[id];
                lists[id] = lists[id]->next;
                delete temp;

                char msg[40];
                sprintf(msg, "Head node (%d) removed", removed);
                notify("NODE DELETED", msg, 9);
            }
            else
            {
                notifyErr("List is empty!");
            }
        }

        if(ch == 3)
        {
            char dtitle[40];
            sprintf(dtitle, "LINKED LIST #%d CONTENTS", id);
            displayDS(dtitle, 1);

            if(lists[id] == NULL)
            {
                centerPut(SH / 2, "[ List is empty ]", 8);
            }
            else
            {
                node* t = lists[id];
                int col = 8;
                int row = 8;
                int cnt = 0;

                gxy(8, 7);
                clr(14);
                cout << "HEAD";

                while(t != NULL && col < SW - 20)
                {
                    // Node box
                    sbox(col, row, 7, 3, 9);
                    gxy(col + 2, row + 1);
                    clr(15);
                    printf("%3d", t->data);

                    // Arrow
                    if(t->next != NULL && col + 14 < SW - 15)
                    {
                        gxy(col + 7, row + 1);
                        clr(14);
                        cout << (char)196 << (char)196 << (char)16;
                    }
                    else if(t->next == NULL)
                    {
                        gxy(col + 7, row + 1);
                        clr(12);
                        cout << (char)196 << "NULL";
                    }

                    W(60);

                    col += 10;
                    cnt++;
                    t = t->next;

                    // Wrap to next line
                    if(col > SW - 25 && t != NULL)
                    {
                        col = 8;
                        row += 4;
                        if(row > SH - 8) break;
                    }
                }

                gxy(8, row + 4);
                clr(8);
                printf("Total nodes: %d", cnt);
            }

            displayFooter();
        }
    }
}

void listMain()
{
    int ch, id;

    while(1)
    {
        const char* opts[] = {"Create New List", "Select List", "Visualize All Lists", "Back to Main"};
        const char* icons[] = {"+", ">", "*", "<"};

        drawMenuScreen("LINKED LIST MANAGER", opts, icons, 4, 1, ch);

        if(ch == 4) break;

        if(ch == 1)
        {
            if(listCount >= MAX_DS)
            {
                notifyErr("Maximum lists reached!");
                continue;
            }

            lists[listCount] = NULL;
            listCount++;

            char msg[40];
            sprintf(msg, "List #%d created!", listCount-1);
            notify("LIST CREATED", msg, 10);
            particles(SW/2, SH/2, 12);
        }

        if(ch == 2)
        {
            if(listCount == 0)
            {
                notifyErr("No lists exist! Create one first.");
                continue;
            }

            id = getInput("Enter List ID: ", 9);

            if(id >= 0 && id < listCount)
                listMenu(id);
            else
                notifyErr("Invalid List ID!");
        }

        if(ch == 3)
        {
            int tempData[MAX_DS][MAX_SIZE];
            int tempSize[MAX_DS];
            listToArray(tempData, tempSize);
            visual(tempData, tempSize, listCount, "LINKED LIST");
        }
    }
}

// ================================================================
//                        TREE (BST)
// ================================================================
struct tnode
{
    int data;
    tnode *left, *right;
};

tnode* trees[MAX_DS];
int treeCount = 0;

tnode* insertTree(tnode* r, int v)
{
    if(r == NULL)
    {
        tnode* n = new tnode;
        n->data = v;
        n->left = NULL;
        n->right = NULL;
        return n;
    }

    if(v < r->data)
        r->left = insertTree(r->left, v);
    else
        r->right = insertTree(r->right, v);

    return r;
}

void treeToArray(tnode* r, int a[], int &size)
{
    if(r == NULL) return;
    treeToArray(r->left, a, size);
    a[size] = r->data;
    size++;
    treeToArray(r->right, a, size);
}

// Pretty print tree
void printTreeNode(tnode* r, int x, int y, int spacing)
{
    if(r == NULL || x < 2 || x > SW-6 || y < 4 || y > SH-5) return;

    // Draw node
    gxy(x, y);
    clr(0, 10);
    printf(" %d ", r->data);
    clr(7);

    // Left child
    if(r->left != NULL)
    {
        int nx = x - spacing;
        if(nx >= 4)
        {
            gxy(nx + 2, y + 1);
            clr(8);
            cout << "/";
            printTreeNode(r->left, nx, y + 2, spacing / 2);
        }
    }

    // Right child
    if(r->right != NULL)
    {
        int nx = x + spacing;
        if(nx < SW - 6)
        {
            gxy(x + 3, y + 1);
            clr(8);
            cout << "\\";
            printTreeNode(r->right, nx, y + 2, spacing / 2);
        }
    }
}

void treeMain()
{
    int ch, id, val;

    while(1)
    {
        const char* opts[] = {"Create New Tree", "Insert Value", "Display Tree (Visual)", "Visualize All (Bars)", "Back to Main"};
        const char* icons[] = {"+", "^", "*", "~", "<"};

        drawMenuScreen("BST TREE MANAGER", opts, icons, 5, 2, ch);

        if(ch == 5) break;

        if(ch == 1)
        {
            if(treeCount >= MAX_DS)
            {
                notifyErr("Maximum trees reached!");
                continue;
            }

            trees[treeCount] = NULL;
            treeCount++;

            char msg[40];
            sprintf(msg, "Tree #%d created!", treeCount-1);
            notify("TREE CREATED", msg, 10);
            particles(SW/2, SH/2, 12);
        }

        if(ch == 2)
        {
            if(treeCount == 0)
            {
                notifyErr("No trees exist! Create one first.");
                continue;
            }

            id = getInput("Enter Tree ID: ", 10);

            if(id < 0 || id >= treeCount)
            {
                notifyErr("Invalid Tree ID!");
                continue;
            }

            val = getInput("Enter value to insert: ", 10);
            trees[id] = insertTree(trees[id], val);

            char msg[40];
            sprintf(msg, "Value %d inserted into Tree #%d", val, id);
            notify("INSERTED", msg, 10);
        }

        if(ch == 3)
        {
            if(treeCount == 0)
            {
                notifyErr("No trees exist!");
                continue;
            }

            id = getInput("Enter Tree ID to display: ", 10);

            if(id < 0 || id >= treeCount)
            {
                notifyErr("Invalid Tree ID!");
                continue;
            }

            char dtitle[40];
            sprintf(dtitle, "BST TREE #%d VISUAL", id);
            displayDS(dtitle, 2);

            if(trees[id] == NULL)
            {
                centerPut(SH / 2, "[ Tree is empty ]", 8);
            }
            else
            {
                printTreeNode(trees[id], SW / 2 - 2, 7, 16);
            }

            displayFooter();
        }

        if(ch == 4)
        {
            int data[MAX_DS][MAX_SIZE];
            int size[MAX_DS];

            for(int i = 0; i < treeCount; i++)
            {
                int s = 0;
                treeToArray(trees[i], data[i], s);
                size[i] = s;
            }

            visual(data, size, treeCount, "TREE");
        }
    }
}

// ================================================================
//                        GRAPH
// ================================================================
int graphs[MAX_DS][10][10];
int gnodes[MAX_DS];
int graphCount = 0;

void graphMain()
{
    int ch, id, i, j, n, u, v;

    while(1)
    {
        const char* opts[] = {"Create New Graph", "Add Edge", "Display Adjacency Matrix", "Back to Main"};
        const char* icons[] = {"+", "-", "*", "<"};

        drawMenuScreen("GRAPH MANAGER", opts, icons, 4, 4, ch);

        if(ch == 4) break;

        if(ch == 1)
        {
            if(graphCount >= MAX_DS)
            {
                notifyErr("Maximum graphs reached!");
                continue;
            }

            n = getInput("Enter number of nodes: ", 12);

            if(n <= 0 || n > 10)
            {
                notifyErr("Nodes must be between 1 and 10!");
                continue;
            }

            gnodes[graphCount] = n;
            for(i = 0; i < n; i++)
                for(j = 0; j < n; j++)
                    graphs[graphCount][i][j] = 0;

            graphCount++;

            char msg[40];
            sprintf(msg, "Graph #%d created with %d nodes", graphCount-1, n);
            notify("GRAPH CREATED", msg, 10);
        }

        if(ch == 2)
        {
            if(graphCount == 0)
            {
                notifyErr("No graphs exist! Create one first.");
                continue;
            }

            id = getInput("Enter Graph ID: ", 12);

            if(id < 0 || id >= graphCount)
            {
                notifyErr("Invalid Graph ID!");
                continue;
            }

            u = getInput("Enter node u: ", 12);
            v = getInput("Enter node v: ", 12);

            if(u < 0 || u >= gnodes[id] || v < 0 || v >= gnodes[id])
            {
                notifyErr("Invalid node index!");
                continue;
            }

            graphs[id][u][v] = 1;
            graphs[id][v][u] = 1;

            char msg[50];
            sprintf(msg, "Edge added: %d <--> %d", u, v);
            notify("EDGE ADDED", msg, 10);
        }

        if(ch == 3)
        {
            if(graphCount == 0)
            {
                notifyErr("No graphs exist!");
                continue;
            }

            id = getInput("Enter Graph ID: ", 12);

            if(id < 0 || id >= graphCount)
            {
                notifyErr("Invalid Graph ID!");
                continue;
            }

            char dtitle[40];
            sprintf(dtitle, "GRAPH #%d ADJACENCY MATRIX", id);
            displayDS(dtitle, 4);

            int startX = 15;
            int startY = 8;

            // Column headers
            gxy(startX + 6, startY - 1);
            clr(14);
            for(j = 0; j < gnodes[id]; j++)
                printf("  %d ", j);

            // Row separator
            gxy(startX + 4, startY);
            clr(8);
            for(j = 0; j < gnodes[id] * 4 + 3; j++) cout << (char)196;

            for(i = 0; i < gnodes[id]; i++)
            {
                gxy(startX, startY + 1 + i * 2);
                clr(14);
                printf(" %d ", i);
                clr(8);
                cout << (char)179;

                for(j = 0; j < gnodes[id]; j++)
                {
                    gxy(startX + 6 + j * 4, startY + 1 + i * 2);

                    if(graphs[id][i][j] == 1)
                    {
                        clr(0, 10);
                        cout << " 1 ";
                    }
                    else
                    {
                        clr(8);
                        cout << " 0 ";
                    }

                    W(30);
                }

                clr(7);
            }

            // Summary
            int edges = 0;
            for(i = 0; i < gnodes[id]; i++)
                for(j = i+1; j < gnodes[id]; j++)
                    if(graphs[id][i][j]) edges++;

            gxy(startX, startY + gnodes[id] * 2 + 2);
            clr(8);
            printf("Nodes: %d  |  Edges: %d", gnodes[id], edges);

            displayFooter();
        }
    }
}

// ================================================================
//                    SORTING VISUALIZATION
// ================================================================
void sortingVisual()
{
    system("cls");
    hideCur();
    topBar("  BUBBLE SORT VISUALIZER  ", 4);

    dbox(3, 3, SW - 6, SH - 6, 12);
    dboxMid(3, 5, SW - 6, 12);
    centerPut(4, " BUBBLE SORT - Step by Step ", 14);

    gxy(8, 7);
    clr(11);
    cout << "Enter array size (max 15): ";
    clr(15);
    showCur();
    int n;
    cin >> n;
    hideCur();

    if(n <= 0 || n > 15)
    {
        notifyErr("Size must be between 1 and 15!");
        return;
    }

    int a[20];

    gxy(8, 8);
    clr(11);
    cout << "Enter " << n << " values: ";
    clr(15);
    showCur();
    for(int i = 0; i < n; i++)
        cin >> a[i];
    hideCur();

    int maxVal = 1;
    for(int i = 0; i < n; i++)
        if(a[i] > maxVal) maxVal = a[i];

    int stepNum = 0;

    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n - i - 1; j++)
        {
            stepNum++;

            // Clear area
            fillArea(5, 10, SW - 10, SH - 16, 0);

            char stepLabel[40];
            sprintf(stepLabel, "Step %d: Comparing index [%d] and [%d]", stepNum, j, j+1);
            gxy(8, 10);
            clr(14);
            cout << stepLabel;

            // Draw bars
            int barMaxH = SH - 17;

            for(int k = 0; k < n; k++)
            {
                int barH = (maxVal > 0) ? (a[k] * barMaxH) / maxVal : 0;
                if(barH < 1 && a[k] > 0) barH = 1;
                int bx = 10 + k * 5;
                int by = SH - 6;

                // Color: comparing = yellow, swapped area = green, normal = cyan
                int barCol;
                if(k == j || k == j + 1)
                    barCol = 14; // Yellow - being compared
                else if(k >= n - i)
                    barCol = 10; // Green - sorted
                else
                    barCol = 11; // Cyan - unsorted

                // Draw bar from bottom up
                for(int h = 0; h < barH; h++)
                {
                    gxy(bx, by - h);
                    clr(barCol);
                    cout << (char)219 << (char)219 << (char)219;
                }

                // Value on top
                gxy(bx, by - barH);
                clr(15);
                printf("%3d", a[k]);
            }

            W(300);

            // Swap if needed
            if(a[j] > a[j+1])
            {
                int t = a[j];
                a[j] = a[j+1];
                a[j+1] = t;

                gxy(8, 11);
                clr(12);
                printf("SWAPPED [%d]=%d <-> [%d]=%d", j, a[j], j+1, a[j+1]);
                Beep(600, 60);

                // Redraw after swap
                fillArea(5, 12, SW - 10, SH - 18, 0);

                for(int k = 0; k < n; k++)
                {
                    int barH = (maxVal > 0) ? (a[k] * barMaxH) / maxVal : 0;
                    if(barH < 1 && a[k] > 0) barH = 1;
                    int bx = 10 + k * 5;
                    int by = SH - 6;

                    int barCol;
                    if(k == j || k == j+1)
                        barCol = 10; // Green after swap
                    else if(k >= n - i)
                        barCol = 10;
                    else
                        barCol = 11;

                    for(int h = 0; h < barH; h++)
                    {
                        gxy(bx, by - h);
                        clr(barCol);
                        cout << (char)219 << (char)219 << (char)219;
                    }

                    gxy(bx, by - barH);
                    clr(15);
                    printf("%3d", a[k]);
                }

                W(200);
            }
            else
            {
                gxy(8, 11);
                clr(10);
                cout << "No swap needed.";
                W(200);
            }
        }
    }

    // Final sorted display
    fillArea(5, 10, SW - 10, SH - 16, 0);
    centerPut(12, "SORTING COMPLETE!", 10);

    int barMaxH = SH - 17;

    for(int k = 0; k < n; k++)
    {
        int barH = (maxVal > 0) ? (a[k] * barMaxH) / maxVal : 0;
        if(barH < 1 && a[k] > 0) barH = 1;
        int bx = 10 + k * 5;
        int by = SH - 6;

        // Rainbow gradient
        int rainbow[] = {9, 11, 10, 14, 12, 13, 1, 3, 2, 5};

        for(int h = 0; h < barH; h++)
        {
            gxy(bx, by - h);
            clr(rainbow[k % 10]);
            cout << (char)219 << (char)219 << (char)219;
            W(15);
        }

        gxy(bx, by - barH);
        clr(15);
        printf("%3d", a[k]);
    }

    sfxSuccess();

    gxy(8, SH - 5);
    clr(8);
    cout << "Sorted array: ";
    clr(10);
    for(int i = 0; i < n; i++)
        cout << a[i] << " ";

    fillArea(3, SH - 4, SW - 6, 1, 0);
    centerPut(SH - 4, "[ Press any key to continue ]", 14);
    getch();
}

// ================================================================
//                        MAIN MENU
// ================================================================
int main()
{
    startupScreen();

    int ch;

    while(1)
    {
        const char* opts[] = {
            "Array",
            "Stack",
            "Queue",
            "Set",
            "Linked List",
            "Binary Search Tree",
            "Graph",
            "Sorting Visualizer",
            "Exit"
        };

        const char* icons[] = {
            "[=]",
            "|+|",
            ">>>",
            "{.}",
            "o>o",
            "/o\\",
            "o-o",
            "123",
            " X "
        };

        system("cls");
        hideCur();

        // Main background frame
        dbox(0, 0, SW, SH, 14);
        dboxMid(0, 2, SW, 14);

        // Title area
        fillArea(1, 1, SW - 2, 1, 1);
        gxy(3, 1);
        clr(14, 1);
        cout << (char)4 << " DATA STRUCTURE VISUALIZER";
        gxy(SW - 22, 1);
        clr(7, 1);
        cout << "PREMIUM EDITION";

        // Subtitle
        gxy(15, 3);
        clr(11);
        cout << "Select a data structure to explore, visualize, and interact with";

        // Decorative line
        gxy(5, 4);
        clr(8);
        for(int i = 0; i < SW - 10; i++) cout << (char)196;

        // Menu items
        int sel = 0;
        int menuY = 5;
        int menuCount = 9;

        for(int i = 0; i < menuCount; i++)
            drawMenuItem(12, menuY + i * 3, i + 1, opts[i], icons[i], 1, (i == sel));

        // Footer info
        gxy(12, menuY + menuCount * 3 + 1);
        clr(8);
        cout << "UP/DOWN arrows  |  ENTER select  |  Number keys 1-9";

        // Navigation loop
        while(true)
        {
            int k = getch();

            if(k == 0 || k == 224)
            {
                k = getch();
                int prev = sel;

                if(k == 72 && sel > 0) sel--;
                if(k == 80 && sel < menuCount - 1) sel++;

                if(prev != sel)
                {
                    sfxClick();
                    drawMenuItem(12, menuY + prev * 3, prev + 1, opts[prev], icons[prev], 1, 0);
                    drawMenuItem(12, menuY + sel * 3, sel + 1, opts[sel], icons[sel], 1, 1);
                }
            }
            else if(k == 13)
            {
                sfxPop();
                ch = sel + 1;
                break;
            }
            else if(k >= '1' && k <= '9')
            {
                int idx = k - '1';
                if(idx < menuCount)
                {
                    sfxPop();
                    int prev = sel;
                    sel = idx;
                    drawMenuItem(12, menuY + prev * 3, prev + 1, opts[prev], icons[prev], 1, 0);
                    drawMenuItem(12, menuY + sel * 3, sel + 1, opts[sel], icons[sel], 1, 1);
                    W(150);
                    ch = sel + 1;
                    break;
                }
            }
        }

        // Route to selected module
        switch(ch)
        {
            case 1: sweepIn(3, 3);  arrayMain();    break;
            case 2: sweepIn(2, 3);  stackMain();    break;
            case 3: sweepIn(5, 3);  queueMain();    break;
            case 4: sweepIn(6, 3);  setMain();      break;
            case 5: sweepIn(1, 3);  listMain();     break;
            case 6: sweepIn(2, 3);  treeMain();     break;
            case 7: sweepIn(4, 3);  graphMain();    break;
            case 8: sweepIn(4, 3);  sortingVisual();break;
            case 9:
                wipeScreen(3);
                system("cls");
                centerPut(SH / 2 - 1, "Thank you for using Data Structure Visualizer!", 14);
                centerPut(SH / 2 + 1, "Premium Edition v2.0", 8);
                sfxBoot();
                W(1500);
                return 0;
        }
    }
}
