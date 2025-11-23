// GUI Main Application for UNIDISC ENGINE
// Windows application with graphical interface

#include "include/UniversitySystem.h"
#include "resource.h"
#include <windows.h>
#include <commctrl.h>
#include <string>
#include <sstream>
#include <cstring>

#pragma comment(lib, "comctl32.lib")

// Global variables
HINSTANCE hInst;
UniversitySystem* universitySystem = nullptr;
HWND hwndMain;
HWND hwndTab;
HWND hwndListView;

// Control IDs
#define IDC_TAB_CONTROL 1001
#define IDC_LISTVIEW 1002
#define IDC_BTN_ADD 1003
#define IDC_BTN_EDIT 1004
#define IDC_BTN_DELETE 1005
#define IDC_BTN_REFRESH 1006
#define IDC_BTN_SAVE 1007
#define IDC_BTN_LOAD 1008

// Tab indices
enum TabIndex {
    TAB_STUDENTS = 0,
    TAB_COURSES = 1,
    TAB_FACULTY = 2,
    TAB_ROOMS = 3,
    TAB_MODULES = 4,
    TAB_ENROLLMENTS = 5
};

int currentTab = TAB_STUDENTS;

// Forward declarations
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK AddStudentDlgProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK AddCourseDlgProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK AddFacultyDlgProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK AddRoomDlgProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK EnrollDialogProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK ModuleDlgProc(HWND, UINT, WPARAM, LPARAM);

void InitializeListView(HWND hwnd, int tabIndex);
void PopulateListView(int tabIndex);
void OnTabChanged(int newTab);
void OnAddButton();
void OnDeleteButton();
void OnSaveButton();
void OnLoadButton();
void OnRunModule();
void UpdateActionButtons();

// Helper functions
std::wstring StringToWString(const std::string& str) {
    if (str.empty()) return L"";
    int size = MultiByteToWideChar(CP_UTF8, 0, str.c_str(), -1, nullptr, 0);
    std::wstring result(size, 0);
    MultiByteToWideChar(CP_UTF8, 0, str.c_str(), -1, &result[0], size);
    return result;
}

std::string WStringToString(const std::wstring& wstr) {
    if (wstr.empty()) return "";
    int size = WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), -1, nullptr, 0, nullptr, nullptr);
    std::string result(size, 0);
    WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), -1, &result[0], size, nullptr, nullptr);
    return result;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    hInst = hInstance;
    
    // Initialize system
    universitySystem = new UniversitySystem("FAST University");
    universitySystem->initializeSystem();
    
    // Load data from files if available (start with empty database if no files)
    if (universitySystem->hasDataFiles()) {
        universitySystem->loadAllData();
    }
    
    // Initialize common controls
    INITCOMMONCONTROLSEX icex;
    icex.dwSize = sizeof(INITCOMMONCONTROLSEX);
    icex.dwICC = ICC_LISTVIEW_CLASSES | ICC_TAB_CLASSES;
    InitCommonControlsEx(&icex);
    
    // Register window class
    WNDCLASSEX wcex = {0};
    wcex.cbSize = sizeof(WNDCLASSEX);
    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.hInstance = hInstance;
    wcex.hCursor = LoadCursor(NULL, IDC_ARROW);
    wcex.hbrBackground = CreateSolidBrush(RGB(240, 240, 245)); // Light gray-blue
    wcex.lpszClassName = "UnidiscEngineClass";
    wcex.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    wcex.hIconSm = LoadIcon(NULL, IDI_APPLICATION);
    
    if (!RegisterClassEx(&wcex)) {
        MessageBox(NULL, "Window Registration Failed!", "Error", MB_ICONERROR | MB_OK);
        return 0;
    }
    
    // Create main window
    hwndMain = CreateWindowEx(
        0,
        "UnidiscEngineClass",
        "UNIDISC ENGINE - University Management System | FAST NUCES",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        1400, 800,
        NULL, NULL, hInstance, NULL
    );
    
    if (!hwndMain) {
        MessageBox(NULL, "Window Creation Failed!", "Error", MB_ICONERROR | MB_OK);
        return 0;
    }
    
    ShowWindow(hwndMain, nCmdShow);
    UpdateWindow(hwndMain);
    
    // Message loop
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    
    delete universitySystem;
    return (int)msg.wParam;
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE: {
            // Create tab control
            hwndTab = CreateWindowEx(
                0, WC_TABCONTROL, "",
                WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS,
                10, 10, 1160, 600,
                hwnd, (HMENU)IDC_TAB_CONTROL, hInst, NULL
            );
            
            // Add tabs
            TCITEM tie;
            tie.mask = TCIF_TEXT;
            
            tie.pszText = (LPSTR)"Students";
            TabCtrl_InsertItem(hwndTab, TAB_STUDENTS, &tie);
            
            tie.pszText = (LPSTR)"Courses";
            TabCtrl_InsertItem(hwndTab, TAB_COURSES, &tie);
            
            tie.pszText = (LPSTR)"Faculty";
            TabCtrl_InsertItem(hwndTab, TAB_FACULTY, &tie);
            
            tie.pszText = (LPSTR)"Rooms";
            TabCtrl_InsertItem(hwndTab, TAB_ROOMS, &tie);
            
            tie.pszText = (LPSTR)"Modules";
            TabCtrl_InsertItem(hwndTab, TAB_MODULES, &tie);
            
            tie.pszText = (LPSTR)"Enrollments";
            TabCtrl_InsertItem(hwndTab, TAB_ENROLLMENTS, &tie);
            
            // Create ListView
            hwndListView = CreateWindowEx(
                0, WC_LISTVIEW, "",
                WS_CHILD | WS_VISIBLE | LVS_REPORT | LVS_SINGLESEL | WS_BORDER,
                20, 50, 1140, 480,
                hwnd, (HMENU)IDC_LISTVIEW, hInst, NULL
            );
            
            ListView_SetExtendedListViewStyle(hwndListView, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
            
            // Create buttons with improved labels
            CreateWindow("BUTTON", "+ Add",
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                20, 540, 100, 35,
                hwnd, (HMENU)IDC_BTN_ADD, hInst, NULL);
            
            CreateWindow("BUTTON", "- Delete",
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                130, 540, 100, 35,
                hwnd, (HMENU)IDC_BTN_DELETE, hInst, NULL);
            
            CreateWindow("BUTTON", "Refresh",
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                240, 540, 100, 35,
                hwnd, (HMENU)IDC_BTN_REFRESH, hInst, NULL);
            
            CreateWindow("BUTTON", "Save All",
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                1020, 540, 130, 35,
                hwnd, (HMENU)IDC_BTN_SAVE, hInst, NULL);
            
            CreateWindow("BUTTON", "Load All",
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                1160, 540, 130, 35,
                hwnd, (HMENU)IDC_BTN_LOAD, hInst, NULL);
            
            // Initialize first tab
            InitializeListView(hwndListView, TAB_STUDENTS);
            PopulateListView(TAB_STUDENTS);
            UpdateActionButtons();
            
            break;
        }
        
        case WM_NOTIFY: {
            LPNMHDR pnmhdr = (LPNMHDR)lParam;
            if (pnmhdr->idFrom == IDC_TAB_CONTROL && pnmhdr->code == TCN_SELCHANGE) {
                int newTab = TabCtrl_GetCurSel(hwndTab);
                OnTabChanged(newTab);
            }
            break;
        }
        
        case WM_COMMAND: {
            switch (LOWORD(wParam)) {
                case IDC_BTN_ADD:
                    OnAddButton();
                    break;
                case IDC_BTN_DELETE:
                    OnDeleteButton();
                    break;
                case IDC_BTN_REFRESH:
                    PopulateListView(currentTab);
                    break;
                case IDC_BTN_SAVE:
                    OnSaveButton();
                    break;
                case IDC_BTN_LOAD:
                    OnLoadButton();
                    break;
                case IDC_BTN_RUN_MODULE:
                    OnRunModule();
                    break;
            }
            break;
        }
        
        case WM_SIZE: {
            // Handle window resizing
            int width = LOWORD(lParam);
            int height = HIWORD(lParam);
            if (hwndTab) {
                SetWindowPos(hwndTab, NULL, 10, 10, width - 20, height - 80, SWP_NOZORDER);
            }
            if (hwndListView) {
                SetWindowPos(hwndListView, NULL, 30, 90, width - 60, height - 200, SWP_NOZORDER);
            }

            int buttonY = height - 90;
            int buttonWidth = 110;
            int buttonHeight = 35;

            HWND hAdd = GetDlgItem(hwnd, IDC_BTN_ADD);
            HWND hDelete = GetDlgItem(hwnd, IDC_BTN_DELETE);
            HWND hRefresh = GetDlgItem(hwnd, IDC_BTN_REFRESH);
            HWND hSave = GetDlgItem(hwnd, IDC_BTN_SAVE);
            HWND hLoad = GetDlgItem(hwnd, IDC_BTN_LOAD);

            if (hAdd) {
                SetWindowPos(hAdd, NULL, 30, buttonY, buttonWidth, buttonHeight, SWP_NOZORDER);
            }
            if (hDelete) {
                SetWindowPos(hDelete, NULL, 150, buttonY, buttonWidth, buttonHeight, SWP_NOZORDER);
            }
            if (hRefresh) {
                SetWindowPos(hRefresh, NULL, 270, buttonY, buttonWidth, buttonHeight, SWP_NOZORDER);
            }
            if (hSave) {
                SetWindowPos(hSave, NULL, width - 270, buttonY, 120, buttonHeight, SWP_NOZORDER);
            }
            if (hLoad) {
                SetWindowPos(hLoad, NULL, width - 140, buttonY, 120, buttonHeight, SWP_NOZORDER);
            }
            break;
        }
        
        case WM_DESTROY:
            PostQuitMessage(0);
            break;
            
        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}

void InitializeListView(HWND hwnd, int tabIndex) {
    // Clear existing columns
    while (ListView_DeleteColumn(hwnd, 0));
    
    LVCOLUMN lvc;
    lvc.mask = LVCF_FMT | LVCF_WIDTH | LVCF_TEXT | LVCF_SUBITEM;
    lvc.fmt = LVCFMT_LEFT;
    
    switch (tabIndex) {
        case TAB_STUDENTS:
            lvc.iSubItem = 0;
            lvc.pszText = (LPSTR)"Student ID";
            lvc.cx = 150;
            ListView_InsertColumn(hwnd, 0, &lvc);
            
            lvc.iSubItem = 1;
            lvc.pszText = (LPSTR)"Name";
            lvc.cx = 300;
            ListView_InsertColumn(hwnd, 1, &lvc);
            
            lvc.iSubItem = 2;
            lvc.pszText = (LPSTR)"Semester";
            lvc.cx = 100;
            ListView_InsertColumn(hwnd, 2, &lvc);
            
            lvc.iSubItem = 3;
            lvc.pszText = (LPSTR)"Completed Courses";
            lvc.cx = 200;
            ListView_InsertColumn(hwnd, 3, &lvc);
            break;
            
        case TAB_COURSES:
            lvc.iSubItem = 0;
            lvc.pszText = (LPSTR)"Course ID";
            lvc.cx = 150;
            ListView_InsertColumn(hwnd, 0, &lvc);
            
            lvc.iSubItem = 1;
            lvc.pszText = (LPSTR)"Name";
            lvc.cx = 350;
            ListView_InsertColumn(hwnd, 1, &lvc);
            
            lvc.iSubItem = 2;
            lvc.pszText = (LPSTR)"Credits";
            lvc.cx = 80;
            ListView_InsertColumn(hwnd, 2, &lvc);
            
            lvc.iSubItem = 3;
            lvc.pszText = (LPSTR)"Capacity";
            lvc.cx = 100;
            ListView_InsertColumn(hwnd, 3, &lvc);
            
            lvc.iSubItem = 4;
            lvc.pszText = (LPSTR)"Prerequisites";
            lvc.cx = 200;
            ListView_InsertColumn(hwnd, 4, &lvc);
            break;
            
        case TAB_FACULTY:
            lvc.iSubItem = 0;
            lvc.pszText = (LPSTR)"Faculty ID";
            lvc.cx = 150;
            ListView_InsertColumn(hwnd, 0, &lvc);
            
            lvc.iSubItem = 1;
            lvc.pszText = (LPSTR)"Name";
            lvc.cx = 300;
            ListView_InsertColumn(hwnd, 1, &lvc);
            
            lvc.iSubItem = 2;
            lvc.pszText = (LPSTR)"Department";
            lvc.cx = 250;
            ListView_InsertColumn(hwnd, 2, &lvc);
            
            lvc.iSubItem = 3;
            lvc.pszText = (LPSTR)"Courses";
            lvc.cx = 200;
            ListView_InsertColumn(hwnd, 3, &lvc);
            break;
            
        case TAB_ROOMS:
            lvc.iSubItem = 0;
            lvc.pszText = (LPSTR)"Room ID";
            lvc.cx = 150;
            ListView_InsertColumn(hwnd, 0, &lvc);
            
            lvc.iSubItem = 1;
            lvc.pszText = (LPSTR)"Building";
            lvc.cx = 200;
            ListView_InsertColumn(hwnd, 1, &lvc);
            
            lvc.iSubItem = 2;
            lvc.pszText = (LPSTR)"Capacity";
            lvc.cx = 100;
            ListView_InsertColumn(hwnd, 2, &lvc);
            
            lvc.iSubItem = 3;
            lvc.pszText = (LPSTR)"Type";
            lvc.cx = 150;
            ListView_InsertColumn(hwnd, 3, &lvc);
            break;

        case TAB_MODULES:
            lvc.iSubItem = 0;
            lvc.pszText = (LPSTR)"Module";
            lvc.cx = 250;
            ListView_InsertColumn(hwnd, 0, &lvc);

            lvc.iSubItem = 1;
            lvc.pszText = (LPSTR)"Description";
            lvc.cx = 600;
            ListView_InsertColumn(hwnd, 1, &lvc);
            break;

        case TAB_ENROLLMENTS:
            lvc.iSubItem = 0;
            lvc.pszText = (LPSTR)"Student ID";
            lvc.cx = 140;
            ListView_InsertColumn(hwnd, 0, &lvc);

            lvc.iSubItem = 1;
            lvc.pszText = (LPSTR)"Student Name";
            lvc.cx = 250;
            ListView_InsertColumn(hwnd, 1, &lvc);

            lvc.iSubItem = 2;
            lvc.pszText = (LPSTR)"Course ID";
            lvc.cx = 140;
            ListView_InsertColumn(hwnd, 2, &lvc);

            lvc.iSubItem = 3;
            lvc.pszText = (LPSTR)"Status";
            lvc.cx = 120;
            ListView_InsertColumn(hwnd, 3, &lvc);
            break;
    }
}

void PopulateListView(int tabIndex) {
    ListView_DeleteAllItems(hwndListView);
    
    LVITEM lvi = {0};
    lvi.mask = LVIF_TEXT;
    
    int itemIndex = 0;
    
    switch (tabIndex) {
        case TAB_STUDENTS: {
            const auto& students = universitySystem->getAllStudents();
            for (const auto& [id, student] : students) {
                lvi.iItem = itemIndex;
                lvi.iSubItem = 0;
                std::string sid = student->getID();
                lvi.pszText = const_cast<LPSTR>(sid.c_str());
                ListView_InsertItem(hwndListView, &lvi);
                
                ListView_SetItemText(hwndListView, itemIndex, 1, 
                    const_cast<LPSTR>(student->getName().c_str()));
                
                std::string sem = std::to_string(student->getSemester());
                ListView_SetItemText(hwndListView, itemIndex, 2, const_cast<LPSTR>(sem.c_str()));
                
                // Build completed courses string
                std::string completedStr;
                int count = 0;
                for (const auto& cid : student->getCompletedCourses()) {
                    if (count++ > 0) completedStr += ", ";
                    completedStr += cid;
                }
                ListView_SetItemText(hwndListView, itemIndex, 3, 
                    const_cast<LPSTR>(completedStr.c_str()));
                
                itemIndex++;
            }
            break;
        }
        
        case TAB_COURSES: {
            const auto& courses = universitySystem->getAllCourses();
            for (const auto& [id, course] : courses) {
                lvi.iItem = itemIndex;
                lvi.iSubItem = 0;
                std::string cid = course->getID();
                lvi.pszText = const_cast<LPSTR>(cid.c_str());
                ListView_InsertItem(hwndListView, &lvi);
                
                ListView_SetItemText(hwndListView, itemIndex, 1, 
                    const_cast<LPSTR>(course->getName().c_str()));
                
                std::string credits = std::to_string(course->getCredits());
                ListView_SetItemText(hwndListView, itemIndex, 2, const_cast<LPSTR>(credits.c_str()));
                
                std::string capacity = std::to_string(course->getCapacity());
                ListView_SetItemText(hwndListView, itemIndex, 3, const_cast<LPSTR>(capacity.c_str()));
                
                // Build prerequisites string
                std::string prereqStr;
                int count = 0;
                for (const auto& pid : course->getPrerequisites()) {
                    if (count++ > 0) prereqStr += ", ";
                    prereqStr += pid;
                }
                ListView_SetItemText(hwndListView, itemIndex, 4, 
                    const_cast<LPSTR>(prereqStr.c_str()));
                
                itemIndex++;
            }
            break;
        }
        
        case TAB_FACULTY: {
            const auto& faculty = universitySystem->getAllFaculty();
            for (const auto& [id, fac] : faculty) {
                lvi.iItem = itemIndex;
                lvi.iSubItem = 0;
                std::string fid = fac->getID();
                lvi.pszText = const_cast<LPSTR>(fid.c_str());
                ListView_InsertItem(hwndListView, &lvi);
                
                ListView_SetItemText(hwndListView, itemIndex, 1, 
                    const_cast<LPSTR>(fac->getName().c_str()));
                
                ListView_SetItemText(hwndListView, itemIndex, 2, 
                    const_cast<LPSTR>(fac->getDepartment().c_str()));
                
                // Build courses string
                std::string coursesStr;
                int count = 0;
                for (const auto& cid : fac->getAssignedCourses()) {
                    if (count++ > 0) coursesStr += ", ";
                    coursesStr += cid;
                }
                ListView_SetItemText(hwndListView, itemIndex, 3, 
                    const_cast<LPSTR>(coursesStr.c_str()));
                
                itemIndex++;
            }
            break;
        }
        
        case TAB_ROOMS: {
            const auto& rooms = universitySystem->getAllRooms();
            for (const auto& [id, room] : rooms) {
                lvi.iItem = itemIndex;
                lvi.iSubItem = 0;
                std::string rid = room->getID();
                lvi.pszText = const_cast<LPSTR>(rid.c_str());
                ListView_InsertItem(hwndListView, &lvi);
                
                ListView_SetItemText(hwndListView, itemIndex, 1, 
                    const_cast<LPSTR>(room->getBuilding().c_str()));
                
                std::string capacity = std::to_string(room->getCapacity());
                ListView_SetItemText(hwndListView, itemIndex, 2, const_cast<LPSTR>(capacity.c_str()));
                
                ListView_SetItemText(hwndListView, itemIndex, 3, 
                    const_cast<LPSTR>(room->getType().c_str()));
                
                itemIndex++;
            }
            break;
        }

        case TAB_MODULES: {
            struct ModuleInfo {
                const char* name;
                const char* description;
            };

            const ModuleInfo modules[] = {
                {"Course Scheduler", "Generates prerequisite-compliant course sequences"},
                {"Student Group Manager", "Creates student combinations and lab allocations"},
                {"Induction Verifier", "Confirms multi-step prerequisites via induction"},
                {"Logic Engine", "Applies inference rules to scheduling propositions"},
                {"Set Operations", "Runs discrete set operations and power set analysis"},
                {"Relations Module", "Evaluates relation properties and closures"},
                {"Functions Module", "Checks mappings for injective/surjective behaviour"},
                {"Proof Verifier", "Builds structured proof outlines"},
                {"Consistency Checker", "Detects conflicts across schedules and assignments"}
            };

            for (const auto& module : modules) {
                lvi.iItem = itemIndex;
                lvi.iSubItem = 0;
                lvi.pszText = const_cast<LPSTR>(module.name);
                ListView_InsertItem(hwndListView, &lvi);

                ListView_SetItemText(hwndListView, itemIndex, 1,
                    const_cast<LPSTR>(module.description));

                itemIndex++;
            }
            break;
        }

        case TAB_ENROLLMENTS: {
            const auto& students = universitySystem->getAllStudents();
            for (const auto& [studentId, student] : students) {
                for (const auto& courseId : student->getEnrolledCourses()) {
                    lvi.iItem = itemIndex;
                    lvi.iSubItem = 0;
                    std::string sid = student->getID();
                    lvi.pszText = const_cast<LPSTR>(sid.c_str());
                    ListView_InsertItem(hwndListView, &lvi);

                    ListView_SetItemText(hwndListView, itemIndex, 1,
                        const_cast<LPSTR>(student->getName().c_str()));
                    ListView_SetItemText(hwndListView, itemIndex, 2,
                        const_cast<LPSTR>(courseId.c_str()));
                    ListView_SetItemText(hwndListView, itemIndex, 3,
                        (LPSTR)"Enrolled");

                    itemIndex++;
                }

                for (const auto& courseId : student->getCompletedCourses()) {
                    lvi.iItem = itemIndex;
                    lvi.iSubItem = 0;
                    std::string sid = student->getID();
                    lvi.pszText = const_cast<LPSTR>(sid.c_str());
                    ListView_InsertItem(hwndListView, &lvi);

                    ListView_SetItemText(hwndListView, itemIndex, 1,
                        const_cast<LPSTR>(student->getName().c_str()));
                    ListView_SetItemText(hwndListView, itemIndex, 2,
                        const_cast<LPSTR>(courseId.c_str()));
                    ListView_SetItemText(hwndListView, itemIndex, 3,
                        (LPSTR)"Completed");

                    itemIndex++;
                }
            }
            break;
        }
    }
}

void OnTabChanged(int newTab) {
    currentTab = newTab;
    InitializeListView(hwndListView, newTab);
    PopulateListView(newTab);
    UpdateActionButtons();
}

void OnAddButton() {
    if (currentTab == TAB_MODULES) {
        OnRunModule();
        return;
    }

    INT_PTR result = 0;
    switch (currentTab) {
        case TAB_STUDENTS:
            result = DialogBox(hInst, MAKEINTRESOURCE(IDD_ADD_STUDENT), hwndMain, AddStudentDlgProc);
            if (result == -1) {
                MessageBox(hwndMain, "Failed to create dialog. Check resource file.", "Error", MB_OK | MB_ICONERROR);
            }
            break;
        case TAB_COURSES:
            result = DialogBox(hInst, MAKEINTRESOURCE(IDD_ADD_COURSE), hwndMain, AddCourseDlgProc);
            if (result == -1) {
                MessageBox(hwndMain, "Failed to create dialog. Check resource file.", "Error", MB_OK | MB_ICONERROR);
            }
            break;
        case TAB_FACULTY:
            result = DialogBox(hInst, MAKEINTRESOURCE(IDD_ADD_FACULTY), hwndMain, AddFacultyDlgProc);
            if (result == -1) {
                MessageBox(hwndMain, "Failed to create dialog. Check resource file.", "Error", MB_OK | MB_ICONERROR);
            }
            break;
        case TAB_ROOMS:
            result = DialogBox(hInst, MAKEINTRESOURCE(IDD_ADD_ROOM), hwndMain, AddRoomDlgProc);
            if (result == -1) {
                MessageBox(hwndMain, "Failed to create dialog. Check resource file.", "Error", MB_OK | MB_ICONERROR);
            }
            break;
        case TAB_ENROLLMENTS:
            result = DialogBox(hInst, MAKEINTRESOURCE(IDD_ENROLL_STUDENT), hwndMain, EnrollDialogProc);
            if (result == -1) {
                MessageBox(hwndMain, "Failed to create dialog. Check resource file.", "Error", MB_OK | MB_ICONERROR);
            }
            break;
    }
    if (result == IDOK) {
        PopulateListView(currentTab);
        UpdateActionButtons();
    }
}

void OnDeleteButton() {
    int selectedIndex = ListView_GetNextItem(hwndListView, -1, LVNI_SELECTED);
    if (selectedIndex == -1) {
        MessageBox(hwndMain, "Please select an item to delete", "Information", MB_OK | MB_ICONINFORMATION);
        return;
    }

    if (currentTab == TAB_MODULES) {
        MessageBox(hwndMain, "Module definitions cannot be removed from this dashboard.", "Information", MB_OK | MB_ICONINFORMATION);
        return;
    }
    
    // Confirm deletion
    if (MessageBox(hwndMain, "Are you sure you want to delete this item?", "Confirm Delete", 
                   MB_YESNO | MB_ICONQUESTION) != IDYES) {
        return;
    }
    
    // Get item ID and delete from system
    char id[256];
    ListView_GetItemText(hwndListView, selectedIndex, 0, id, 256);
    std::string itemId = id;
    
    bool success = false;
    switch (currentTab) {
        case TAB_STUDENTS:
            success = universitySystem->deleteStudent(itemId);
            break;
        case TAB_COURSES:
            success = universitySystem->deleteCourse(itemId);
            break;
        case TAB_FACULTY:
            success = universitySystem->deleteFaculty(itemId);
            break;
        case TAB_ROOMS:
            success = universitySystem->deleteRoom(itemId);
            break;
        case TAB_ENROLLMENTS: {
            char courseId[256];
            char status[64];
            ListView_GetItemText(hwndListView, selectedIndex, 2, courseId, 256);
            ListView_GetItemText(hwndListView, selectedIndex, 3, status, 64);

            if (_stricmp(status, "Completed") == 0) {
                success = universitySystem->removeCompletionRecord(itemId, courseId);
            } else {
                success = universitySystem->dropEnrollment(itemId, courseId);
            }
            break;
        }
    }
    
    if (success) {
        universitySystem->saveAllData();
        MessageBox(hwndMain, "Item deleted successfully!", "Success", MB_OK | MB_ICONINFORMATION);
        PopulateListView(currentTab);
        UpdateActionButtons();
    } else {
        MessageBox(hwndMain, "Failed to delete item", "Error", MB_OK | MB_ICONERROR);
    }
}

void OnSaveButton() {
    if (universitySystem->saveAllData()) {
        MessageBox(hwndMain, "All data saved successfully!", "Success", MB_OK | MB_ICONINFORMATION);
    } else {
        MessageBox(hwndMain, "Failed to save data", "Error", MB_OK | MB_ICONERROR);
    }
}

void OnLoadButton() {
    if (MessageBox(hwndMain, "This will reload all data from files. Continue?", 
                   "Confirm", MB_YESNO | MB_ICONQUESTION) == IDYES) {
        if (universitySystem->loadAllData()) {
            MessageBox(hwndMain, "Data loaded successfully!", "Success", MB_OK | MB_ICONINFORMATION);
            PopulateListView(currentTab);
            UpdateActionButtons();
        } else {
            MessageBox(hwndMain, "Failed to load data", "Error", MB_OK | MB_ICONERROR);
        }
    }
}

void OnRunModule() {
    // Implementation for running discrete math modules
    DialogBox(hInst, MAKEINTRESOURCE(IDD_MODULE_RUNNER), hwndMain, ModuleDlgProc);
}

void UpdateActionButtons() {
    HWND hAdd = GetDlgItem(hwndMain, IDC_BTN_ADD);
    HWND hDelete = GetDlgItem(hwndMain, IDC_BTN_DELETE);
    HWND hRefresh = GetDlgItem(hwndMain, IDC_BTN_REFRESH);

    if (hAdd) {
        const char* label = "+ Add";
        if (currentTab == TAB_MODULES) {
            label = "Run Module";
        } else if (currentTab == TAB_ENROLLMENTS) {
            label = "Enroll";
        }
        SetWindowText(hAdd, label);
    }

    if (hDelete) {
        const char* label = "- Delete";
        BOOL enabled = TRUE;
        if (currentTab == TAB_ENROLLMENTS) {
            label = "Remove";
        } else if (currentTab == TAB_MODULES) {
            label = "Disabled";
            enabled = FALSE;
        }
        SetWindowText(hDelete, label);
        EnableWindow(hDelete, enabled);
    }

    if (hRefresh) {
        SetWindowText(hRefresh, "Refresh");
    }
}

// Dialog procedures
INT_PTR CALLBACK AddStudentDlgProc(HWND hwndDlg, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_INITDIALOG:
            SetFocus(GetDlgItem(hwndDlg, IDC_EDIT_ID));
            return TRUE;
            
        case WM_COMMAND:
            if (LOWORD(wParam) == IDOK) {
                char id[256], name[256], semStr[64];
                GetDlgItemText(hwndDlg, IDC_EDIT_ID, id, 256);
                GetDlgItemText(hwndDlg, IDC_EDIT_NAME, name, 256);
                GetDlgItemText(hwndDlg, IDC_EDIT_PARAM1, semStr, 64);
                
                if (strlen(id) == 0 || strlen(name) == 0 || strlen(semStr) == 0) {
                    MessageBox(hwndDlg, "Please fill all fields", "Error", MB_OK | MB_ICONERROR);
                    return TRUE;
                }
                
                std::string studentId = id;
                std::string studentName = name;
                int semester = atoi(semStr);
                
                if (semester < 1 || semester > 8) {
                    MessageBox(hwndDlg, "Semester must be between 1 and 8", "Error", MB_OK | MB_ICONERROR);
                    return TRUE;
                }
                
                universitySystem->addStudent(studentId, studentName, semester);
                universitySystem->saveAllData();
                
                MessageBox(hwndDlg, "Student added successfully!", "Success", MB_OK | MB_ICONINFORMATION);
                
                EndDialog(hwndDlg, IDOK);
                return TRUE;
            } else if (LOWORD(wParam) == IDCANCEL) {
                EndDialog(hwndDlg, IDCANCEL);
                return TRUE;
            }
            break;
    }
    return FALSE;
}

INT_PTR CALLBACK AddCourseDlgProc(HWND hwndDlg, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_INITDIALOG:
            return TRUE;
            
        case WM_COMMAND:
            if (LOWORD(wParam) == IDOK) {
                char id[256], name[256], credStr[64], capStr[64], prereqStr[512];
                GetDlgItemText(hwndDlg, IDC_EDIT_ID, id, 256);
                GetDlgItemText(hwndDlg, IDC_EDIT_NAME, name, 256);
                GetDlgItemText(hwndDlg, IDC_EDIT_PARAM1, credStr, 64);
                GetDlgItemText(hwndDlg, IDC_EDIT_PARAM2, capStr, 64);
                GetDlgItemText(hwndDlg, IDC_EDIT_PARAM3, prereqStr, 512);
                
                if (strlen(id) == 0 || strlen(name) == 0) {
                    MessageBox(hwndDlg, "Please fill required fields", "Error", MB_OK | MB_ICONERROR);
                    return TRUE;
                }
                
                std::string courseId = id;
                std::string courseName = name;
                int credits = atoi(credStr);
                int capacity = atoi(capStr);
                
                universitySystem->addCourse(courseId, courseName, credits, capacity);
                
                // Add prerequisites if provided
                if (strlen(prereqStr) > 0) {
                    std::string prereqs = prereqStr;
                    auto prereqList = Utils::split(prereqs, ',');
                    Course* course = universitySystem->getCourse(courseId);
                    if (course) {
                        for (const auto& prereq : prereqList) {
                            if (!prereq.empty()) {
                                course->addPrerequisite(prereq);
                            }
                        }
                    }
                }
                
                universitySystem->saveAllData();
                
                MessageBox(hwndDlg, "Course added successfully!", "Success", MB_OK | MB_ICONINFORMATION);
                
                EndDialog(hwndDlg, IDOK);
                return TRUE;
            } else if (LOWORD(wParam) == IDCANCEL) {
                EndDialog(hwndDlg, IDCANCEL);
                return TRUE;
            }
            break;
    }
    return FALSE;
}

INT_PTR CALLBACK AddFacultyDlgProc(HWND hwndDlg, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_INITDIALOG:
            return TRUE;
            
        case WM_COMMAND:
            if (LOWORD(wParam) == IDOK) {
                char id[256], name[256], dept[256];
                GetDlgItemText(hwndDlg, IDC_EDIT_ID, id, 256);
                GetDlgItemText(hwndDlg, IDC_EDIT_NAME, name, 256);
                GetDlgItemText(hwndDlg, IDC_EDIT_PARAM1, dept, 256);
                
                if (strlen(id) == 0 || strlen(name) == 0 || strlen(dept) == 0) {
                    MessageBox(hwndDlg, "Please fill all fields", "Error", MB_OK | MB_ICONERROR);
                    return TRUE;
                }
                
                std::string facultyId = id;
                std::string facultyName = name;
                std::string department = dept;
                
                universitySystem->addFaculty(facultyId, facultyName, department);
                universitySystem->saveAllData();
                
                MessageBox(hwndDlg, "Faculty added successfully!", "Success", MB_OK | MB_ICONINFORMATION);
                
                EndDialog(hwndDlg, IDOK);
                return TRUE;
            } else if (LOWORD(wParam) == IDCANCEL) {
                EndDialog(hwndDlg, IDCANCEL);
                return TRUE;
            }
            break;
    }
    return FALSE;
}

INT_PTR CALLBACK AddRoomDlgProc(HWND hwndDlg, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_INITDIALOG:
            return TRUE;
            
        case WM_COMMAND:
            if (LOWORD(wParam) == IDOK) {
                char id[256], building[256], capStr[64], type[256];
                GetDlgItemText(hwndDlg, IDC_EDIT_ID, id, 256);
                GetDlgItemText(hwndDlg, IDC_EDIT_NAME, building, 256);
                GetDlgItemText(hwndDlg, IDC_EDIT_PARAM1, capStr, 64);
                GetDlgItemText(hwndDlg, IDC_EDIT_PARAM2, type, 256);
                
                if (strlen(id) == 0 || strlen(building) == 0 || strlen(type) == 0) {
                    MessageBox(hwndDlg, "Please fill all fields", "Error", MB_OK | MB_ICONERROR);
                    return TRUE;
                }
                
                std::string roomId = id;
                std::string buildingName = building;
                int capacity = atoi(capStr);
                std::string roomType = type;
                
                if (capacity < 1) {
                    MessageBox(hwndDlg, "Capacity must be at least 1", "Error", MB_OK | MB_ICONERROR);
                    return TRUE;
                }
                
                universitySystem->addRoom(roomId, buildingName, capacity, roomType);
                universitySystem->saveAllData();
                
                MessageBox(hwndDlg, "Room added successfully!", "Success", MB_OK | MB_ICONINFORMATION);
                
                EndDialog(hwndDlg, IDOK);
                return TRUE;
            } else if (LOWORD(wParam) == IDCANCEL) {
                EndDialog(hwndDlg, IDCANCEL);
                return TRUE;
            }
            break;
    }
    return FALSE;
}

INT_PTR CALLBACK EnrollDialogProc(HWND hwndDlg, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_INITDIALOG: {
            HWND hStudent = GetDlgItem(hwndDlg, IDC_COMBO_STUDENT);
            HWND hCourse = GetDlgItem(hwndDlg, IDC_COMBO_COURSE);

            const auto& students = universitySystem->getAllStudents();
            for (const auto& [id, student] : students) {
                SendMessage(hStudent, CB_ADDSTRING, 0, (LPARAM)id.c_str());
            }
            if (!students.empty()) {
                SendMessage(hStudent, CB_SETCURSEL, 0, 0);
            }

            const auto& courses = universitySystem->getAllCourses();
            for (const auto& [id, course] : courses) {
                SendMessage(hCourse, CB_ADDSTRING, 0, (LPARAM)id.c_str());
            }
            if (!courses.empty()) {
                SendMessage(hCourse, CB_SETCURSEL, 0, 0);
            }

            return TRUE;
        }

        case WM_COMMAND:
            if (LOWORD(wParam) == IDOK) {
                HWND hStudent = GetDlgItem(hwndDlg, IDC_COMBO_STUDENT);
                HWND hCourse = GetDlgItem(hwndDlg, IDC_COMBO_COURSE);

                int studentSel = (int)SendMessage(hStudent, CB_GETCURSEL, 0, 0);
                int courseSel = (int)SendMessage(hCourse, CB_GETCURSEL, 0, 0);

                if (studentSel == CB_ERR || courseSel == CB_ERR) {
                    MessageBox(hwndDlg, "Please select both a student and a course.", "Error", MB_OK | MB_ICONERROR);
                    return TRUE;
                }

                char studentId[256];
                char courseId[256];
                SendMessage(hStudent, CB_GETLBTEXT, studentSel, (LPARAM)studentId);
                SendMessage(hCourse, CB_GETLBTEXT, courseSel, (LPARAM)courseId);

                bool markCompleted = (IsDlgButtonChecked(hwndDlg, IDC_CHECK_COMPLETED) == BST_CHECKED);
                bool success = false;

                if (markCompleted) {
                    success = universitySystem->markCourseCompleted(studentId, courseId);
                } else {
                    success = universitySystem->enrollStudentInCourse(studentId, courseId);
                }

                if (success) {
                    universitySystem->saveAllData();
                    MessageBox(hwndDlg, markCompleted ? "Completion recorded." : "Student enrolled successfully!", "Success", MB_OK | MB_ICONINFORMATION);
                    EndDialog(hwndDlg, IDOK);
                } else {
                    MessageBox(hwndDlg, "Operation failed. Verify prerequisites and capacity.", "Error", MB_OK | MB_ICONERROR);
                }
                return TRUE;
            } else if (LOWORD(wParam) == IDCANCEL) {
                EndDialog(hwndDlg, IDCANCEL);
                return TRUE;
            }
            break;
    }
    return FALSE;
}

INT_PTR CALLBACK ModuleDlgProc(HWND hwndDlg, UINT message, WPARAM wParam, LPARAM lParam) {
    // Stub for module runner dialog
    switch (message) {
        case WM_INITDIALOG: {
            // Populate combo box with modules
            HWND hCombo = GetDlgItem(hwndDlg, IDC_COMBO_MODULE);
            SendMessage(hCombo, CB_ADDSTRING, 0, (LPARAM)"Module 1: Course Scheduling");
            SendMessage(hCombo, CB_ADDSTRING, 0, (LPARAM)"Module 2: Student Groups");
            SendMessage(hCombo, CB_ADDSTRING, 0, (LPARAM)"Module 3: Induction");
            SendMessage(hCombo, CB_ADDSTRING, 0, (LPARAM)"Module 4: Logic Engine");
            SendMessage(hCombo, CB_ADDSTRING, 0, (LPARAM)"Module 5: Set Operations");
            SendMessage(hCombo, CB_ADDSTRING, 0, (LPARAM)"Module 6: Relations");
            SendMessage(hCombo, CB_ADDSTRING, 0, (LPARAM)"Module 7: Functions");
            SendMessage(hCombo, CB_ADDSTRING, 0, (LPARAM)"Module 9: Consistency Checker");
            SendMessage(hCombo, CB_SETCURSEL, 0, 0);
            return TRUE;
        }
        
        case WM_COMMAND:
            if (LOWORD(wParam) == IDC_BTN_RUN_MODULE) {
                HWND hCombo = GetDlgItem(hwndDlg, IDC_COMBO_MODULE);
                int selection = SendMessage(hCombo, CB_GETCURSEL, 0, 0);
                
                std::string output = "Module " + std::to_string(selection + 1) + 
                                     " demonstration would run here.\r\n\r\n";
                output += "This is a placeholder. Connect to actual module demo functions.";
                
                SetDlgItemText(hwndDlg, IDC_EDIT_OUTPUT, output.c_str());
                return TRUE;
            } else if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL) {
                EndDialog(hwndDlg, LOWORD(wParam));
                return TRUE;
            }
            break;
    }
    return FALSE;
}
