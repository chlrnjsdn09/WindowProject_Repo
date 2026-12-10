// cmdProject1.cpp : 이 파일에는 'main' 함수가 포함됩니다. 거기서 프로그램 실행이 시작되고 종료됩니다.
//

#include <iostream>
#include <Windows.h>
#include <math.h>
#include "LineAlgebra.h"
using namespace MyGraphic;
#define PI 3.141592f

int main()
{
    system("mode con: cols=100 lines=30");
    int sw = 100; //시스템 화면 크기(너비) 
    int sh = 30;  //시스템 화면 크기(높이) 
    int cx = sw / 2 + 0.5f; //시스템 화면 중점(x)
    int cy = sh / 2 + 0.5f; //시스템 화면 중점(y)
    while(1)
    {
        Rect(-20 + cx, -10 + cy, 20 + cx, 10 + cy);
        //for(int i = 0; i <10; i++) Dot(cx + i, cy + i);
        //TwoPointLine(cx, cy, cx + 10, cy + 10);
        //TwoPointLine(cx, cy, cx - 10, cy + 10);
        //TwoPointLine(cx, cy, cx + 10, cy - 10);
        //TwoPointLine(cx, cy, cx - 10, cy - 10);
        //TwoPointLine(cx, cy, cx + 10, cy + 0);
        //TwoPointLine(cx, cy, cx - 10, cy + 0);
        //TwoPointLine(cx, cy, cx + 0, cy - 10);
        //TwoPointLine(cx, cy, cx - 0, cy - 10);
        for (int i = 0; i < 360; i+=10)
        {
            float theta = PI / 180.f * (float)i;
            int x = ((float)cos(theta) - (float)sin(theta)) * 10;
            int y = ((float)cos(theta) + (float)sin(theta)) * 10;
            //TwoPointLine(cx, cy, cx + x, cy + y);
            Dot(cx + x, cy + y);
        }
        Sleep(1);
    }
    system("PAUSE");
}

// 프로그램 실행: <Ctrl+F5> 또는 [디버그] > [디버깅하지 않고 시작] 메뉴
// 프로그램 디버그: <F5> 키 또는 [디버그] > [디버깅 시작] 메뉴

// 시작을 위한 팁: 
//   1. [솔루션 탐색기] 창을 사용하여 파일을 추가/관리합니다.
//   2. [팀 탐색기] 창을 사용하여 소스 제어에 연결합니다.
//   3. [출력] 창을 사용하여 빌드 출력 및 기타 메시지를 확인합니다.
//   4. [오류 목록] 창을 사용하여 오류를 봅니다.
//   5. [프로젝트] > [새 항목 추가]로 이동하여 새 코드 파일을 만들거나, [프로젝트] > [기존 항목 추가]로 이동하여 기존 코드 파일을 프로젝트에 추가합니다.
//   6. 나중에 이 프로젝트를 다시 열려면 [파일] > [열기] > [프로젝트]로 이동하고 .sln 파일을 선택합니다.
