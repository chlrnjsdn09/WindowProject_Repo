// GameManager.cpp : 게임 루프 상태와 라이프사이클을 담당하는 싱글톤 클래스의 구현입니다.
//

#include "pch.h"
#include "GameManager.h"

//
//  비트맵 원본 데이터입니다.
//
//  원본에서는 파일 전역 배열이었으나, 헤더를 깨끗하게 유지하기 위해
//  익명 네임스페이스 안에 두어 이 번역단위(.cpp)에서만 보이게 했습니다.
//
namespace
{
    //이미지 자체인데, 1bit이미지 //흑백
    //BYTE bitImage[] = {
    //	0xC3, 0xFF, 
    //	0xBD, 0xFF,
    //	0x66, 0xFF,
    //	0x5A, 0xFF,
    //	0x5A, 0xFF,
    //	0x66, 0xFF,
    //	0xBD, 0xFF,
    //	0xC3, 0xFF,
    //};

    BYTE bitImage[][16] = {
        {
        0xE7, 0xFF,
        0xC3, 0xFF,
        0x81, 0xFF,
        0x24, 0xFF,
        0x00, 0xFF,
        0xC3, 0xFF,
        0x81, 0xFF,
        0x5A, 0xFF,
        },
        {
        0xE7, 0xFF,
        0xC3, 0xFF,
        0x81, 0xFF,
        0x12, 0xFF,
        0x00, 0xFF,
        0xC3, 0xFF,
        0x81, 0xFF,
        0xAD, 0xFF,
        }
    };
}

//
//  함수: GameManager::GetInstance()
//
//  용도: 유일한 GameManager 인스턴스를 반환합니다.
//        함수 내 static 변수를 사용하므로 첫 호출 시 생성되고,
//        프로그램 종료 시 자동으로 소멸합니다. (Meyers Singleton)
//
GameManager& GameManager::GetInstance()
{
    static GameManager instance;
    return instance;
}

void GameManager::Awake()
{
}

void GameManager::Start(HWND hWnd)
{
    m_hWnd = hWnd; // 게임이 붙을 메인 윈도우 핸들만 기억해 둡니다.

    m_ScreenDC = GetDC(m_hWnd); //화면DC 선언

    //이미지를 모으는 작업 (크기는 클라이언트 영역에 맞춥니다)
    m_MemoryDC = CreateCompatibleDC(m_ScreenDC); //메모리 DC 생성
    RECT rc = {};
    GetClientRect(m_hWnd, &rc);
    ResizeBuffer(rc.right - rc.left, rc.bottom - rc.top);

    //실제이미지 생성
    m_ImageDC[0] = CreateCompatibleDC(m_ScreenDC); //이미지 DC 생성
    m_hImage[0] = CreateBitmap(8, 8, 1, 1, bitImage[0]); //1bit 흑백이미지 1면 너비 8 높이 8을 bitImage 데이터를 가지고 생성
    SelectObject(m_ImageDC[0], m_hImage[0]);//DC와 비트맵 연결 //포인터와 데이터 연결
    m_ImageDC[1] = CreateCompatibleDC(m_ScreenDC); //이미지 DC 생성
    m_hImage[1] = CreateBitmap(8, 8, 1, 1, bitImage[1]); //1bit 흑백이미지 1면 너비 8 높이 8을 bitImage 데이터를 가지고 생성
    SelectObject(m_ImageDC[1], m_hImage[1]);//DC와 비트맵 연결 //포인터와 데이터 연결
}

//
//  함수: GameManager::ResizeBuffer(int, int)
//
//  용도: 메모리DC에 연결된 비트맵을 클라이언트 영역 크기로 다시 만듭니다.
//        창 크기가 바뀌어도 화면 전체를 더블버퍼링할 수 있게 합니다.
//
void GameManager::ResizeBuffer(int width, int height)
{
    if (width <= 0 || height <= 0) return;                     // 최소화 상태 등은 무시
    if (width == m_nWidth && height == m_nHeight && m_hBitmap) return; // 크기 변화 없음

    HBITMAP hNew = CreateCompatibleBitmap(m_ScreenDC, width, height);
    if (hNew == nullptr) return;

    HBITMAP hPrev = (HBITMAP)SelectObject(m_MemoryDC, hNew);   //DC와 새 비트맵 연결
    if (m_hOldBitmap == nullptr) m_hOldBitmap = hPrev;         //최초 1회: 원래 비트맵 보관
    if (m_hBitmap != nullptr) DeleteObject(m_hBitmap);         //이전 백버퍼 삭제

    m_hBitmap = hNew;
    m_nWidth  = width;
    m_nHeight = height;
}

//
//  함수: GameManager::DrawCenterRectAndCursorLine(HDC)
//
//  용도: 1) 윈도우(클라이언트 영역) 중심을 기준으로 800x600 사각형을 그립니다.
//        2) GDI 선 그리기 함수(MoveToEx/LineTo)로 화면 중심 → 마우스 커서 선을 그립니다.
//        매 프레임 커서 위치를 다시 읽으므로 커서가 움직이면 선이 바로 갱신됩니다.
//
void GameManager::DrawCenterRectAndCursorLine(HDC hdc)
{
    // 화면(클라이언트 영역) 중심
    const int cx = m_nWidth / 2;
    const int cy = m_nHeight / 2;

    // ---- 중심 기준 800x600 사각형 ----
    const int left   = cx - RECT_W / 2;
    const int top    = cy - RECT_H / 2;
    const int right  = left + RECT_W;
    const int bottom = top + RECT_H;

    HPEN    hRectPen  = CreatePen(PS_SOLID, 2, RGB(0, 0, 255));
    HGDIOBJ hOldPen   = SelectObject(hdc, hRectPen);
    HGDIOBJ hOldBrush = SelectObject(hdc, GetStockObject(NULL_BRUSH)); // 내부는 비워 둡니다.
    Rectangle(hdc, left, top, right, bottom);
    SelectObject(hdc, hOldBrush);

    // ---- 화면 중심 → 커서 선 ----
    POINT cursor = {};
    GetCursorPos(&cursor);             // 화면(스크린) 좌표
    ScreenToClient(m_hWnd, &cursor);   // 클라이언트 좌표로 변환

    HPEN hLinePen = CreatePen(PS_SOLID, 1, RGB(255, 0, 0));
    SelectObject(hdc, hLinePen);
    MoveToEx(hdc, cx, cy, nullptr);    // 시작점: 화면 중심
    LineTo(hdc, cursor.x, cursor.y);   // 끝점: 커서 위치

    SelectObject(hdc, hOldPen);
    DeleteObject(hLinePen);
    DeleteObject(hRectPen);

    // 좌표 표시
    wchar_t strTemp[128] = L"";
    wsprintf(strTemp, L"center = (%d, %d), cursor = (%d, %d)", cx, cy, cursor.x, cursor.y);
    TextOut(hdc, 0, 20, strTemp, (int)wcslen(strTemp));
}

void GameManager::Update()
{
    // 창 크기가 바뀌었으면 백버퍼도 맞춰 다시 만듭니다.
    RECT rc = {};
    GetClientRect(m_hWnd, &rc);
    ResizeBuffer(rc.right - rc.left, rc.bottom - rc.top);
    if (m_hBitmap == nullptr) return;

    PatBlt(m_MemoryDC, 0, 0, m_nWidth, m_nHeight, WHITENESS); //흰색 배경으로 초기화

    //===================================================================
    //FPS 및 프레임 표시
    m_nCount++;
    wchar_t strTemp[128] = L"";
    wsprintf(strTemp, L"FPS = %06d, frame = %06d", m_nFPS, m_nCount);
    TextOut(m_MemoryDC, 0, 0, strTemp, (int)wcslen(strTemp));
    //===================================================================

    // 이미지 출력
    //StretchBlt(m_MemoryDC, 100, 100, 256, 256, m_ImageDC[m_nAniOn], 0, 0, 8, 8, SRCCOPY); //8x8 데모 스프라이트 (숨김)

    DrawCenterRectAndCursorLine(m_MemoryDC); //중심 사각형 + 중심→커서 선

    BitBlt(m_ScreenDC, 0, 0, m_nWidth, m_nHeight, m_MemoryDC, 0, 0, SRCCOPY); //메모리DC 모아진 이미지를 화면에 출력
}

void GameManager::Release()
{
    DeleteDC(m_ImageDC[0]);     //실제 이미지 DC 지우기 (비트맵보다 먼저 해제)
    DeleteObject(m_hImage[0]);  //실제 이미지 데이터 지우기
    DeleteDC(m_ImageDC[1]);
    DeleteObject(m_hImage[1]);

    if (m_hOldBitmap != nullptr) SelectObject(m_MemoryDC, m_hOldBitmap);
    DeleteDC(m_MemoryDC);       //모으는 DC 지우기
    DeleteObject(m_hBitmap);    //모으는 DC 데이터 지우기

    ReleaseDC(m_hWnd, m_ScreenDC); //화면 DC 지우기 //메인 DC지우기

    m_MemoryDC = nullptr; m_hBitmap = nullptr; m_hOldBitmap = nullptr; m_ScreenDC = nullptr;
    m_ImageDC[0] = m_ImageDC[1] = nullptr; m_hImage[0] = m_hImage[1] = nullptr;
    m_nWidth = m_nHeight = 0;
}

//
//  함수: GameManager::OnFpsTimer()
//
//  용도: 1초마다 호출되어 그동안 그린 프레임 수(m_nCount)를 초당 프레임에 기록합니다.
//
void GameManager::OnFpsTimer()
{
    m_nFPS = m_nCount;
    m_nCount = 0;
}

//
//  함수: GameManager::ToggleAnimation()
//
//  용도: 애니메이션 프레임 인덱스를 0 <-> 1로 토글합니다.
//
void GameManager::ToggleAnimation()
{
    (m_nAniOn == 0) ? m_nAniOn = 1 : m_nAniOn = 0;
}
