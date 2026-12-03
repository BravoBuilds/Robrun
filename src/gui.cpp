#ifdef _WIN32
#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <commctrl.h>
#include <commdlg.h>
#include <array>
#include <algorithm>
#include <string>
#include <cwchar>
#include "robrun/offsets.hpp"

#pragma comment(lib, "Comctl32.lib")
#pragma comment(lib, "Comdlg32.lib")
namespace {
constexpr int kListId=1001;
HWND g_list=nullptr;
struct Row { const wchar_t* category; const wchar_t* name; const wchar_t* value; const wchar_t* kind; };
constexpr std::array<Row, 34> kRows{{
    {L"Global", L"GameObjectManager", L"0x2230768", L"UnityPlayer + offset"},
    {L"Core", L"GameModel.BattleModel", L"0x10", L"Field"},
    {L"Core", L"BattleModel.AimTargetModel", L"0x198", L"Field"},
    {L"Core", L"BattleModel.BattleEntitiesModel", L"0x90", L"Field"},
    {L"Core", L"UnityEntry.Game", L"0x28", L"Field"},
    {L"Camera", L"AimTargetModel.CharacterId", L"0x10", L"Field"},
    {L"Camera", L"AimTargetModel.TargetType", L"0x14", L"Field"},
    {L"Camera", L"CameraState.FieldOfView", L"0xB0", L"Field"},
    {L"Camera", L"CameraState.RawPosition", L"0xFC", L"Field"},
    {L"Camera", L"PlayerRotationInputModel.Yaw", L"0x10", L"Field"},
    {L"Entities", L"BattleCharacterModel.LookDirection", L"0x70", L"Field"},
    {L"Entities", L"BattleEntitiesModel.Models", L"0x50", L"Field"},
    {L"Entities", L"BattleUpdater.BattleEntitiesUpdater", L"0x90", L"Field"},
    {L"World", L"WorldEntitiesModel.Containers", L"0x20", L"Field"},
    {L"World", L"WorldEntitiesModel.Loots", L"0x38", L"Field"},
    {L"World", L"WorldEntitiesModel.Doors", L"0x48", L"Field"},
    {L"World", L"WorldEntitiesModel.Cars", L"0x60", L"Field"},
    {L"Vehicles", L"CarModel.Transform", L"0xC0", L"Field"},
    {L"Vehicles", L"CarHandling.ForwardMaxVelocity", L"0x10", L"Field"},
    {L"Vehicles", L"HelicopterModel.Transform", L"0x70", L"Field"},
    {L"Voice", L"BattleCharacterSlotData.Nickname", L"0x30", L"Field"},
    {L"RVA / UnityPlayer", L"ProcessActiveCamera push call", L"0xDCFA68", L"RVA"},
    {L"RVA / UnityPlayer", L"PushStateToUnityCamera", L"0xDCFAF0", L"RVA"},
    {L"RVA / UnityPlayer", L"OutputCamera", L"0xDD1780", L"RVA"},
    {L"RVA / UnityPlayer", L"Cursor lock add", L"0xF15C00", L"RVA"},
    {L"RVA / UnityPlayer", L"Cursor lock remove", L"0xF15C70", L"RVA"},
    {L"RVA / GameAssembly", L"SetRotation", L"0xC4A800", L"RVA"},
    {L"RVA / GameAssembly", L"Camera.GetFieldOfView", L"0x61F3340", L"RVA"},
    {L"RVA / GameAssembly", L"Camera.SetClearColour", L"0x61F5DB0", L"RVA"},
    {L"RVA / GameAssembly", L"Fog get", L"0x6223D40", L"RVA"},
    {L"RVA / GameAssembly", L"Fog set", L"0x62246F0", L"RVA"},
    {L"RVA / GameAssembly", L"GameObject.SetActive", L"0x62A0DC0", L"RVA"},
    {L"RVA / GameAssembly", L"Transform.GetPosition", L"0x62E3960", L"RVA"},
    {L"RVA / GameAssembly", L"Renderer.GetColour", L"0x62E3B60", L"RVA"}
}};

void add_column(HWND list, int index, const wchar_t* title, int width) {
    LVCOLUMNW column{};
    column.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM;
    column.pszText = const_cast<wchar_t*>(title);
    column.cx = width;
    column.iSubItem = index;
    SendMessageW(list, LVM_INSERTCOLUMNW, index, reinterpret_cast<LPARAM>(&column));
}

void add_row(HWND list, int index, const Row& row) {
    LVITEMW item{};
    item.mask = LVIF_TEXT;
    item.iItem = index;
    item.iSubItem = 0;
    item.pszText = const_cast<wchar_t*>(row.category);
    const int inserted = static_cast<int>(SendMessageW(list, LVM_INSERTITEMW, 0, reinterpret_cast<LPARAM>(&item)));
    item.iSubItem = 1; item.pszText = const_cast<wchar_t*>(row.name); SendMessageW(list, LVM_SETITEMTEXTW, inserted, reinterpret_cast<LPARAM>(&item));
    item.iSubItem = 2; item.pszText = const_cast<wchar_t*>(row.value); SendMessageW(list, LVM_SETITEMTEXTW, inserted, reinterpret_cast<LPARAM>(&item));
    item.iSubItem = 3; item.pszText = const_cast<wchar_t*>(row.kind); SendMessageW(list, LVM_SETITEMTEXTW, inserted, reinterpret_cast<LPARAM>(&item));
}


constexpr COLORREF bg=RGB(17,19,27), panel=RGB(27,30,42), ink=RGB(230,232,240), muted=RGB(155,164,185);
COLORREF accent=RGB(167,139,250);
HBRUSH bgBrush=nullptr;
HFONT font=nullptr;
int page=0, radius=95;
HWND wnd=nullptr, slider=nullptr, status=nullptr;
std::array<HWND,6> nav{};
std::array<HWND,3> actions{};
std::array<HWND,3> combat{};
std::array<HWND,6> players{};
std::array<HWND,3> world{};
std::array<HWND,2> radar{};
std::array<bool,3> cv{true,true,false};
std::array<bool,6> pv{true,true,true,true,true,false};
std::array<bool,3> wv{true,true,true};
std::array<bool,2> rv{true,true};
constexpr const wchar_t* pages[]={L"Dashboard",L"Combat",L"Players",L"World",L"Radar",L"Settings"};
constexpr const wchar_t* cn[]={L"Crosshair preview",L"FOV circle",L"Sample target marker"};
constexpr const wchar_t* pn[]={L"Box",L"Skeleton",L"Health bar",L"Name",L"Distance",L"Snapline"};
constexpr const wchar_t* wn[]={L"Loot markers",L"Vehicle markers",L"Object markers"};
constexpr const wchar_t* rn[]={L"Sample players",L"Sample world objects"};

void label(HDC dc,int x,int y,const wchar_t* s,COLORREF c=ink){
    SetTextColor(dc,c); SetBkMode(dc,TRANSPARENT);
    TextOutW(dc,x,y,s,static_cast<int>(wcslen(s)));
}
void rect(HDC dc,int x,int y,int w,int h,COLORREF c){
    RECT r{x,y,x+w,y+h}; HBRUSH b=CreateSolidBrush(c); FillRect(dc,&r,b); DeleteObject(b);
}
void line(HDC dc,int x,int y,int a,int b,COLORREF c,int width=1){
    HPEN pen=CreatePen(PS_SOLID,width,c); auto old=SelectObject(dc,pen);
    MoveToEx(dc,x,y,nullptr); LineTo(dc,a,b); SelectObject(dc,old); DeleteObject(pen);
}
void ring(HDC dc,int x,int y,int r,COLORREF c){
    HPEN pen=CreatePen(PS_SOLID,1,c); auto p=SelectObject(dc,pen);
    auto b=SelectObject(dc,GetStockObject(HOLLOW_BRUSH));
    Ellipse(dc,x-r,y-r,x+r,y+r); SelectObject(dc,b); SelectObject(dc,p); DeleteObject(pen);
}
void outline(HDC dc,int x,int y,int w,int h,COLORREF c){
    line(dc,x,y,x+w,y,c);line(dc,x+w,y,x+w,y+h,c);
    line(dc,x+w,y+h,x,y+h,c);line(dc,x,y+h,x,y,c);
}
HWND control(const wchar_t* cls,const wchar_t* title,DWORD style,int id){
    HWND h=CreateWindowW(cls,title,WS_CHILD|style,0,0,1,1,wnd,
        reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),GetModuleHandleW(nullptr),nullptr);
    SendMessageW(h,WM_SETFONT,reinterpret_cast<WPARAM>(font),TRUE); return h;
}
template<size_t N> void checks(std::array<HWND,N>& a,const wchar_t* const* names,const std::array<bool,N>& values,int base){
    for(size_t i=0;i<N;++i){
        a[i]=control(L"BUTTON",names[i],BS_AUTOCHECKBOX|WS_TABSTOP,base+static_cast<int>(i));
        SendMessageW(a[i],BM_SETCHECK,values[i]?BST_CHECKED:BST_UNCHECKED,0);
    }
}
template<size_t N> void place(std::array<HWND,N>& a,bool visible){
    for(size_t i=0;i<N;++i){
        MoveWindow(a[i],200,112+static_cast<int>(i)*36,225,29,TRUE);
        ShowWindow(a[i],visible?SW_SHOW:SW_HIDE);
    }
}
template<size_t N> void sync(std::array<HWND,N>& a,const std::array<bool,N>& values){
    for(size_t i=0;i<N;++i) SendMessageW(a[i],BM_SETCHECK,values[i]?BST_CHECKED:BST_UNCHECKED,0);
}
std::wstring profilePath(){
    wchar_t p[MAX_PATH]{};
    DWORD n=GetTempPathW(MAX_PATH,p);
    return n && n<MAX_PATH ? std::wstring(p)+L"Robrun-preview.ini" : L"Robrun-preview.ini";
}
template<size_t N> void profileArray(const wchar_t* section,std::array<bool,N>& a,bool save){
    const auto path=profilePath();
    for(size_t i=0;i<N;++i){
        const auto key=std::to_wstring(i);
        if(save) WritePrivateProfileStringW(section,key.c_str(),a[i]?L"1":L"0",path.c_str());
        else a[i]=GetPrivateProfileIntW(section,key.c_str(),a[i],path.c_str())!=0;
    }
}
void profile(bool save){
    auto path=profilePath();
    profileArray(L"Combat",cv,save);profileArray(L"Players",pv,save);
    profileArray(L"World",wv,save);profileArray(L"Radar",rv,save);
    if(save){
        WritePrivateProfileStringW(L"Settings",L"Radius",std::to_wstring(radius).c_str(),path.c_str());
        WritePrivateProfileStringW(L"Settings",L"Color",std::to_wstring(accent).c_str(),path.c_str());
    }else{
        radius=std::clamp(static_cast<int>(GetPrivateProfileIntW(L"Settings",L"Radius",95,path.c_str())),20,160);
        accent=GetPrivateProfileIntW(L"Settings",L"Color",RGB(167,139,250),path.c_str()) & 0xFFFFFF;
        sync(combat,cv);sync(players,pv);sync(world,wv);sync(radar,rv);
        SendMessageW(slider,TBM_SETPOS,TRUE,radius);
    }
    SetWindowTextW(status,save?L"Profile saved in temporary folder":L"Profile loaded (defaults if absent)");
    InvalidateRect(wnd,nullptr,TRUE);
}
void layout(){
    RECT r{};GetClientRect(wnd,&r);
    for(int i=0;i<6;++i) MoveWindow(nav[i],14,84+48*i,156,38,TRUE);
    place(combat,page==1);place(players,page==2);place(world,page==3);place(radar,page==4);
    MoveWindow(slider,200,246,225,35,TRUE); ShowWindow(slider,page==1?SW_SHOW:SW_HIDE);
    for(int i=0;i<3;++i){
        MoveWindow(actions[i],200,114+i*44,225,34,TRUE);
        ShowWindow(actions[i],page==5?SW_SHOW:SW_HIDE);
    }
    MoveWindow(status,200,255,460,30,TRUE);ShowWindow(status,page==5?SW_SHOW:SW_HIDE);
    MoveWindow(g_list,200,190,std::max(1L,r.right-220),std::max(1L,r.bottom-228),TRUE);
    ShowWindow(g_list,page==0?SW_SHOW:SW_HIDE);
    InvalidateRect(wnd,nullptr,TRUE);
}
void paint(HDC dc){
    RECT r{};GetClientRect(wnd,&r);
    rect(dc,0,0,r.right,r.bottom,bg);rect(dc,0,0,184,r.bottom,panel);
    SelectObject(dc,font);
    label(dc,18,24,L"ROBRUN",accent); label(dc,18,48,L"PREVIEW / DEMO",muted);
    label(dc,200,25,pages[page],accent);
    label(dc,200,54,L"Simulation only | No connection to game memory",muted);
    if(page==0){
        label(dc,200,95,L"Target label: ROB RUN.exe (not connected)");
        label(dc,200,122,L"GameAssembly / UnityPlayer - supplied build metadata",muted);
        label(dc,200,147,L"Reference offsets (not runtime validated)",muted);
        return;
    }
    if(page==5){
        label(dc,200,310,L"Profiles are stored locally in the temporary directory.",muted);return;
    }
    int x=450,y=95,w=std::max(300L,r.right-x-20),h=std::max(350L,r.bottom-y-25);
    rect(dc,x,y,w,h,panel);label(dc,x+18,y+15,L"SIMULATED SCENE",muted);
    int cx=x+w/2,cy=y+h/2;
    if(page==1){
        if(cv[0]){line(dc,cx-17,cy,cx+17,cy,accent,2);line(dc,cx,cy-17,cx,cy+17,accent,2);}
        if(cv[1])ring(dc,cx,cy,radius,accent);
        if(cv[2]){ring(dc,cx+55,cy-35,12,RGB(244,180,90));label(dc,cx+72,cy-44,L"Sample");}
        label(dc,200,288,(L"Preview radius: "+std::to_wstring(radius)).c_str(),muted);
    }else if(page==2){
        for(int i=0;i<3;++i){
            int px=x+(i+1)*w/4,py=cy-65+i%2*20;
            if(pv[0])outline(dc,px-30,py-22,60,145,accent);
            if(pv[1]){ring(dc,px,py,11,ink);line(dc,px,py+12,px,py+65,ink,3);line(dc,px-21,py+38,px,py+20,ink,3);line(dc,px,py+20,px+21,py+38,ink,3);line(dc,px,py+65,px-17,py+112,ink,3);line(dc,px,py+65,px+17,py+112,ink,3);}
            if(pv[2]){rect(dc,px-37,py-22,4,145,muted);rect(dc,px-37,py+12+i*12,4,111-i*12,RGB(80,210,150));}
            if(pv[3])label(dc,px-29,py-46,(L"Dummy "+std::to_wstring(i+1)).c_str());
            if(pv[4])label(dc,px-20,py+132,(std::to_wstring(12+i*16)+L" m").c_str(),muted);
            if(pv[5])line(dc,cx,y+h-12,px,py+123,accent);
        }
    }else if(page==3){
        if(wv[0]){outline(dc,cx-115,cy-35,45,32,accent);label(dc,cx-115,cy+4,L"Loot");}
        if(wv[1]){outline(dc,cx+25,cy-20,90,44,accent);label(dc,cx+25,cy+33,L"Vehicle");}
        if(wv[2]){outline(dc,cx-20,cy+70,38,55,muted);label(dc,cx-20,cy+131,L"Object");}
    }else if(page==4){
        int rad=std::min(w,h)/3;
        ring(dc,cx,cy,rad,muted);ring(dc,cx,cy,rad/2,muted);
        line(dc,cx-rad,cy,cx+rad,cy,muted);line(dc,cx,cy-rad,cx,cy+rad,muted);
        rect(dc,cx-3,cy-3,6,6,ink);
        if(rv[0]){rect(dc,cx-rad/2,cy-rad/3,8,8,accent);rect(dc,cx+rad/3,cy+rad/2,8,8,accent);}
        if(rv[1])rect(dc,cx+rad/2,cy-rad/3,8,8,RGB(244,180,90));
    }
}
LRESULT CALLBACK window_proc(HWND window,UINT msg,WPARAM wp,LPARAM lp){
    switch(msg){
    case WM_CREATE:{
        wnd=window;
        INITCOMMONCONTROLSEX init{sizeof(init),ICC_LISTVIEW_CLASSES|ICC_BAR_CLASSES};
        InitCommonControlsEx(&init);
        bgBrush=CreateSolidBrush(bg);
        font=CreateFontW(-17,0,0,0,FW_NORMAL,FALSE,FALSE,FALSE,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Segoe UI");
        for(int i=0;i<6;++i){nav[i]=control(L"BUTTON",pages[i],BS_PUSHBUTTON|WS_VISIBLE|WS_TABSTOP,100+i);}
        checks(combat,cn,cv,200);checks(players,pn,pv,300);checks(world,wn,wv,400);checks(radar,rn,rv,500);
        slider=control(TRACKBAR_CLASSW,L"",TBS_AUTOTICKS|WS_TABSTOP,600);
        SendMessageW(slider,TBM_SETRANGE,TRUE,MAKELPARAM(20,160));SendMessageW(slider,TBM_SETPOS,TRUE,radius);
        actions[0]=control(L"BUTTON",L"Choose preview color",BS_PUSHBUTTON|WS_TABSTOP,700);
        actions[1]=control(L"BUTTON",L"Save profile",BS_PUSHBUTTON|WS_TABSTOP,701);
        actions[2]=control(L"BUTTON",L"Load profile",BS_PUSHBUTTON|WS_TABSTOP,702);
        status=control(L"STATIC",L"No profile action yet",0,703);
        g_list=control(WC_LISTVIEWW,L"",LVS_REPORT|LVS_SINGLESEL, kListId);
        ListView_SetExtendedListViewStyle(g_list,LVS_EX_FULLROWSELECT|LVS_EX_GRIDLINES);
        add_column(g_list,0,L"Category",155);add_column(g_list,1,L"Name",300);
        add_column(g_list,2,L"Value",110);add_column(g_list,3,L"Type",160);
        for(size_t i=0;i<kRows.size();++i)add_row(g_list,static_cast<int>(i),kRows[i]);
        layout();return 0;
    }
    case WM_GETMINMAXINFO:{
        auto* m=reinterpret_cast<MINMAXINFO*>(lp);m->ptMinTrackSize={1020,650};return 0;
    }
    case WM_SIZE:if(g_list)layout();return 0;
    case WM_HSCROLL:if(reinterpret_cast<HWND>(lp)==slider){radius=static_cast<int>(SendMessageW(slider,TBM_GETPOS,0,0));InvalidateRect(window,nullptr,TRUE);}return 0;
    case WM_COMMAND:{
        int id=LOWORD(wp);
        if(id>=100&&id<106){page=id-100;layout();return 0;}
        auto checked=[&](){return SendMessageW(reinterpret_cast<HWND>(lp),BM_GETCHECK,0,0)==BST_CHECKED;};
        if(id>=200&&id<203)cv[id-200]=checked();
        else if(id>=300&&id<306)pv[id-300]=checked();
        else if(id>=400&&id<403)wv[id-400]=checked();
        else if(id>=500&&id<502)rv[id-500]=checked();
        else if(id==700){
            static COLORREF custom[16]{};
            CHOOSECOLORW cc{};cc.lStructSize=sizeof(cc);cc.hwndOwner=window;cc.rgbResult=accent;cc.lpCustColors=custom;cc.Flags=CC_RGBINIT|CC_FULLOPEN;
            if(ChooseColorW(&cc))accent=cc.rgbResult;
        }else if(id==701)profile(true);else if(id==702)profile(false);
        InvalidateRect(window,nullptr,TRUE);return 0;
    }
    case WM_CTLCOLORSTATIC:case WM_CTLCOLORBTN:{
        HDC dc=reinterpret_cast<HDC>(wp);SetTextColor(dc,ink);SetBkColor(dc,bg);return reinterpret_cast<LRESULT>(bgBrush);
    }
    case WM_PAINT:{PAINTSTRUCT ps{};HDC dc=BeginPaint(window,&ps);paint(dc);EndPaint(window,&ps);return 0;}
    case WM_DESTROY:DeleteObject(font);DeleteObject(bgBrush);PostQuitMessage(0);return 0;
    default:return DefWindowProcW(window,msg,wp,lp);
    }
}
}
namespace robrun {
int run_gui(){
    auto instance=GetModuleHandleW(nullptr);
    WNDCLASSEXW wc{};wc.cbSize=sizeof(wc);wc.lpfnWndProc=window_proc;wc.hInstance=instance;
    wc.hCursor=LoadCursorW(nullptr,IDC_ARROW);wc.lpszClassName=L"RobrunPreview";
    if(!RegisterClassExW(&wc)&&GetLastError()!=ERROR_CLASS_ALREADY_EXISTS)return 1;
    HWND window=CreateWindowExW(0,wc.lpszClassName,L"Robrun - Simulation Dashboard",
        WS_OVERLAPPEDWINDOW|WS_CLIPCHILDREN,CW_USEDEFAULT,CW_USEDEFAULT,1120,730,nullptr,nullptr,instance,nullptr);
    if(!window)return 1;ShowWindow(window,SW_SHOW);UpdateWindow(window);
    MSG msg{};int result;while((result=GetMessageW(&msg,nullptr,0,0))>0){TranslateMessage(&msg);DispatchMessageW(&msg);}
    return result<0?1:static_cast<int>(msg.wParam);
}
}
#else
namespace robrun {int run_gui(){return 0;}}
#endif
