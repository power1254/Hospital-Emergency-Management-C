#include <windows.h>
#include "urgences.h"

/* GUI Control Identifiers */
#define ID_EDIT_ID       101
#define ID_EDIT_NOM      102
#define ID_EDIT_HEURE    103
#define ID_EDIT_URG      104
#define ID_EDIT_SRV      105
#define ID_EDIT_K        106

#define ID_BTN_AJOUTER   201
#define ID_BTN_PRENDRE   202
#define ID_BTN_SUPPR     203
#define ID_BTN_MODIF     204
#define ID_BTN_RECH      205
#define ID_BTN_COMPTER   206
#define ID_BTN_SEPARER   207
#define ID_BTN_FUSION    208
#define ID_BTN_KIEME     209
#define ID_BTN_DOUBLONS  210
#define ID_BTN_STATS     211
#define ID_BTN_SAVE      212
#define ID_BTN_LOAD      213
#define ID_BTN_DEMO      214
#define ID_BTN_QUITTER   215

Patient *liste_attente = NULL;
StatsGlobales stats = {0};

HWND hEditId, hEditNom, hEditHeure, hEditUrg, hEditSrv, hEditK, hStatusLog;
HFONT hFontTitle, hFontBold, hFontNormal;

/* Visually draws the singly linked list (Nodes + Arrows -> NULL) */
void DessinerListeChainee(HDC hdc, RECT rectArea) {
    HBRUSH bgBrush = CreateSolidBrush(RGB(20, 27, 45));
    FillRect(hdc, &rectArea, bgBrush);
    DeleteObject(bgBrush);

    SetBkMode(hdc, TRANSPARENT);
    SelectObject(hdc, hFontBold);
    SetTextColor(hdc, RGB(148, 163, 184));
    TextOutA(hdc, rectArea.left + 15, rectArea.top + 10,
             "SINGLY LINKED LIST VISUALIZATION (HEAD -> ... -> NULL) :", 56);

    if (liste_attente == NULL) {
        SetTextColor(hdc, RGB(239, 68, 68));
        TextOutA(hdc, rectArea.left + 20, rectArea.top + 55, "HEAD -> NULL  (Waiting list is empty)", 37);
        return;
    }

    int x = rectArea.left + 20;
    int y = rectArea.top + 45;
    int boxW = 145, boxH = 85, gap = 35;

    Patient *courant = liste_attente;
    int index = 1;
    HPEN penArrow = CreatePen(PS_SOLID, 2, RGB(56, 189, 248));

    while (courant != NULL) {
        if (x + boxW + gap > rectArea.right - 20) {
            x = rectArea.left + 20;
            y += boxH + 25;
            if (y + boxH > rectArea.bottom - 10) break;
        }

        /* Color by urgency level: 1=Red, 2=Orange, 3=Green */
        COLORREF cardColor = RGB(34, 197, 94);
        if (courant->niveau_urgence == 1) cardColor = RGB(220, 38, 38);
        else if (courant->niveau_urgence == 2) cardColor = RGB(234, 88, 12);

        RECT box = {x, y, x + boxW, y + boxH};
        HBRUSH cardBrush = CreateSolidBrush(cardColor);
        FillRect(hdc, &box, cardBrush);
        DeleteObject(cardBrush);

        /* White border */
        FrameRect(hdc, &box, (HBRUSH)GetStockObject(WHITE_BRUSH));

        char line1[64], line2[64], line3[64];
        snprintf(line1, sizeof(line1), "#%d | ID: %d (Urg %d)", index++, courant->id, courant->niveau_urgence);
        snprintf(line2, sizeof(line2), "%s", courant->nom);
        snprintf(line3, sizeof(line3), "%s | %s", courant->heure_arrivee, courant->service);

        SetTextColor(hdc, RGB(255, 255, 255));
        SelectObject(hdc, hFontBold);
        TextOutA(hdc, x + 8, y + 8, line1, (int)strlen(line1));
        TextOutA(hdc, x + 8, y + 32, line2, (int)strlen(line2));
        SelectObject(hdc, hFontNormal);
        TextOutA(hdc, x + 8, y + 56, line3, (int)strlen(line3));

        /* Arrow to next node */
        int midY = y + boxH / 2;
        SelectObject(hdc, penArrow);
        MoveToEx(hdc, x + boxW, midY, NULL);
        LineTo(hdc, x + boxW + gap - 5, midY);
        LineTo(hdc, x + boxW + gap - 12, midY - 5);
        MoveToEx(hdc, x + boxW + gap - 5, midY, NULL);
        LineTo(hdc, x + boxW + gap - 12, midY + 5);

        x += boxW + gap;
        courant = courant->suivant;
    }

    SetTextColor(hdc, RGB(56, 189, 248));
    SelectObject(hdc, hFontBold);
    TextOutA(hdc, x, y + boxH / 2 - 8, "NULL", 4);
    DeleteObject(penArrow);
}

void SetLog(const char *msg) {
    SetWindowTextA(hStatusLog, msg);
}

void ChargerExempleSujet() {
    liberer_liste(&liste_attente);
    stats.nb_pris_en_charge = 0;
    ajouter_patient_gui(&liste_attente, 101, "Ali", "09:00", 3, "General");
    ajouter_patient_gui(&liste_attente, 102, "Sara", "09:05", 1, "Cardiology");
    ajouter_patient_gui(&liste_attente, 103, "Amine", "09:10", 2, "Traumatology");
    ajouter_patient_gui(&liste_attente, 104, "Lina", "09:15", 1, "ICU");
    ajouter_patient_gui(&liste_attente, 105, "Yacine", "09:20", 3, "Pediatrics");
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_CREATE: {
            hFontTitle = CreateFontA(20, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                                     OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, "Segoe UI");
            hFontBold = CreateFontA(15, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                                    OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, "Segoe UI");
            hFontNormal = CreateFontA(14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                                      OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, "Segoe UI");

            /* Right-side input fields */
            int rx = 740;
            CreateWindowA("STATIC", "Patient ID :", WS_VISIBLE | WS_CHILD, rx, 20, 90, 20, hwnd, NULL, NULL, NULL);
            hEditId = CreateWindowA("EDIT", "106", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER, rx + 95, 18, 120, 24, hwnd, (HMENU)ID_EDIT_ID, NULL, NULL);

            CreateWindowA("STATIC", "Full Name :", WS_VISIBLE | WS_CHILD, rx, 52, 90, 20, hwnd, NULL, NULL, NULL);
            hEditNom = CreateWindowA("EDIT", "Karim", WS_VISIBLE | WS_CHILD | WS_BORDER, rx + 95, 50, 120, 24, hwnd, (HMENU)ID_EDIT_NOM, NULL, NULL);

            CreateWindowA("STATIC", "Arrival :", WS_VISIBLE | WS_CHILD, rx, 84, 90, 20, hwnd, NULL, NULL, NULL);
            hEditHeure = CreateWindowA("EDIT", "09:30", WS_VISIBLE | WS_CHILD | WS_BORDER, rx + 95, 82, 120, 24, hwnd, (HMENU)ID_EDIT_HEURE, NULL, NULL);

            CreateWindowA("STATIC", "Urgency (1-3):", WS_VISIBLE | WS_CHILD, rx, 116, 90, 20, hwnd, NULL, NULL, NULL);
            hEditUrg = CreateWindowA("EDIT", "1", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER, rx + 95, 114, 120, 24, hwnd, (HMENU)ID_EDIT_URG, NULL, NULL);

            CreateWindowA("STATIC", "Department :", WS_VISIBLE | WS_CHILD, rx, 148, 90, 20, hwnd, NULL, NULL, NULL);
            hEditSrv = CreateWindowA("EDIT", "Emergency", WS_VISIBLE | WS_CHILD | WS_BORDER, rx + 95, 146, 120, 24, hwnd, (HMENU)ID_EDIT_SRV, NULL, NULL);

            CreateWindowA("STATIC", "Position k :", WS_VISIBLE | WS_CHILD, rx, 180, 90, 20, hwnd, NULL, NULL, NULL);
            hEditK = CreateWindowA("EDIT", "2", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER, rx + 95, 178, 120, 24, hwnd, (HMENU)ID_EDIT_K, NULL, NULL);

            /* Action buttons (cleanly sized for GitHub showcase) */
            CreateWindowA("BUTTON", "1. Register Patient", WS_VISIBLE | WS_CHILD, rx, 215, 215, 28, hwnd, (HMENU)ID_BTN_AJOUTER, NULL, NULL);
            CreateWindowA("BUTTON", "2. Admit Next Patient", WS_VISIBLE | WS_CHILD, rx, 248, 215, 28, hwnd, (HMENU)ID_BTN_PRENDRE, NULL, NULL);
            CreateWindowA("BUTTON", "3. Delete Patient (ID)", WS_VISIBLE | WS_CHILD, rx, 281, 215, 28, hwnd, (HMENU)ID_BTN_SUPPR, NULL, NULL);
            CreateWindowA("BUTTON", "4. Update Urgency", WS_VISIBLE | WS_CHILD, rx, 314, 215, 28, hwnd, (HMENU)ID_BTN_MODIF, NULL, NULL);
            CreateWindowA("BUTTON", "5. Search Patient (ID)", WS_VISIBLE | WS_CHILD, rx, 347, 215, 28, hwnd, (HMENU)ID_BTN_RECH, NULL, NULL);
            CreateWindowA("BUTTON", "7. Count All", WS_VISIBLE | WS_CHILD, rx, 380, 105, 28, hwnd, (HMENU)ID_BTN_COMPTER, NULL, NULL);
            CreateWindowA("BUTTON", "10. k-th Last", WS_VISIBLE | WS_CHILD, rx + 110, 380, 105, 28, hwnd, (HMENU)ID_BTN_KIEME, NULL, NULL);
            CreateWindowA("BUTTON", "8. Split List", WS_VISIBLE | WS_CHILD, rx, 413, 105, 28, hwnd, (HMENU)ID_BTN_SEPARER, NULL, NULL);
            CreateWindowA("BUTTON", "9. Merge Lists", WS_VISIBLE | WS_CHILD, rx + 110, 413, 105, 28, hwnd, (HMENU)ID_BTN_FUSION, NULL, NULL);
            CreateWindowA("BUTTON", "11. Deduplicate", WS_VISIBLE | WS_CHILD, rx, 446, 105, 28, hwnd, (HMENU)ID_BTN_DOUBLONS, NULL, NULL);
            CreateWindowA("BUTTON", "12. Statistics", WS_VISIBLE | WS_CHILD, rx + 110, 446, 105, 28, hwnd, (HMENU)ID_BTN_STATS, NULL, NULL);
            CreateWindowA("BUTTON", "13. Save Data", WS_VISIBLE | WS_CHILD, rx, 479, 105, 28, hwnd, (HMENU)ID_BTN_SAVE, NULL, NULL);
            CreateWindowA("BUTTON", "14. Load Data", WS_VISIBLE | WS_CHILD, rx + 110, 479, 105, 28, hwnd, (HMENU)ID_BTN_LOAD, NULL, NULL);
            CreateWindowA("BUTTON", "Reset Data", WS_VISIBLE | WS_CHILD, rx, 512, 105, 28, hwnd, (HMENU)ID_BTN_DEMO, NULL, NULL);
            CreateWindowA("BUTTON", "15. Exit", WS_VISIBLE | WS_CHILD, rx + 110, 512, 105, 28, hwnd, (HMENU)ID_BTN_QUITTER, NULL, NULL);

            /* Bottom status log box */
            hStatusLog = CreateWindowA("EDIT", "Ready. Sample dataset loaded automatically.",
                                       WS_VISIBLE | WS_CHILD | WS_BORDER | ES_MULTILINE | ES_READONLY | WS_VSCROLL,
                                       15, 435, 710, 105, hwnd, NULL, NULL, NULL);

            ChargerExempleSujet();
            break;
        }

        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            RECT canvasRect = {15, 15, 725, 420};
            DessinerListeChainee(hdc, canvasRect);
            EndPaint(hwnd, &ps);
            break;
        }

        case WM_COMMAND: {
            int wmId = LOWORD(wParam);
            char bufId[20], bufNom[50], bufHeure[15], bufUrg[10], bufSrv[40], bufK[10], logMsg[512];
            GetWindowTextA(hEditId, bufId, sizeof(bufId));
            GetWindowTextA(hEditNom, bufNom, sizeof(bufNom));
            GetWindowTextA(hEditHeure, bufHeure, sizeof(bufHeure));
            GetWindowTextA(hEditUrg, bufUrg, sizeof(bufUrg));
            GetWindowTextA(hEditSrv, bufSrv, sizeof(bufSrv));
            GetWindowTextA(hEditK, bufK, sizeof(bufK));

            int id = atoi(bufId);
            int urg = atoi(bufUrg);
            int k = atoi(bufK);

            switch (wmId) {
                case ID_BTN_AJOUTER: {
                    int res = ajouter_patient_gui(&liste_attente, id, bufNom, bufHeure, urg, bufSrv);
                    if (res == 1) snprintf(logMsg, sizeof(logMsg), "SUCCESS: Patient %s (ID %d, Urgency %d) registered.", bufNom, id, urg);
                    else if (res == 0) snprintf(logMsg, sizeof(logMsg), "REJECTED: Patient ID %d already exists!", id);
                    else snprintf(logMsg, sizeof(logMsg), "ERROR: Please verify input fields (Urgency must be 1, 2, or 3).");
                    SetLog(logMsg);
                    break;
                }
                case ID_BTN_PRENDRE: {
                    Patient *p = prendre_en_charge_gui(&liste_attente, &stats);
                    if (p) {
                        snprintf(logMsg, sizeof(logMsg), "ADMITTED: [ID %d] %s | Urgency %d | Dept: %s -> Status: In Consultation",
                                 p->id, p->nom, p->niveau_urgence, p->service);
                        free(p);
                    } else {
                        snprintf(logMsg, sizeof(logMsg), "No patients currently waiting.");
                    }
                    SetLog(logMsg);
                    break;
                }
                case ID_BTN_SUPPR: {
                    if (supprimer_patient(&liste_attente, id))
                        snprintf(logMsg, sizeof(logMsg), "DELETED: Patient ID %d removed from waiting list.", id);
                    else
                        snprintf(logMsg, sizeof(logMsg), "NOT FOUND: No patient with ID %d.", id);
                    SetLog(logMsg);
                    break;
                }
                case ID_BTN_MODIF: {
                    int res = modifier_urgence(&liste_attente, id, urg);
                    if (res == 1) snprintf(logMsg, sizeof(logMsg), "UPDATED: Urgency of patient %d changed to %d and repositioned.", id, urg);
                    else if (res == 0) snprintf(logMsg, sizeof(logMsg), "NOT FOUND: Patient ID %d does not exist.", id);
                    else snprintf(logMsg, sizeof(logMsg), "ERROR: Invalid urgency level (must be 1-3).");
                    SetLog(logMsg);
                    break;
                }
                case ID_BTN_RECH: {
                    Patient *p = rechercher_patient_ptr(liste_attente, id);
                    if (p) snprintf(logMsg, sizeof(logMsg), "FOUND: ID=%d | Name=%s | Arrival=%s | Urgency=%d | Dept=%s | Status=%s",
                                    p->id, p->nom, p->heure_arrivee, p->niveau_urgence, p->service, p->etat);
                    else snprintf(logMsg, sizeof(logMsg), "SEARCH: Patient ID %d not found.", id);
                    SetLog(logMsg);
                    break;
                }
                case ID_BTN_COMPTER: {
                    snprintf(logMsg, sizeof(logMsg), "COUNT: There are currently %d patient(s) waiting.", compter_patients(liste_attente));
                    SetLog(logMsg);
                    break;
                }
                case ID_BTN_SEPARER: {
                    Patient *l1 = NULL, *l2 = NULL;
                    separer_patients(&liste_attente, &l1, &l2);
                    snprintf(logMsg, sizeof(logMsg), "SPLIT: List 1 (Critical) = %d patient(s) | List 2 (Urgent/Normal) = %d patient(s).\r\n(Lists re-merged for continuous visualization).",
                             compter_patients(l1), compter_patients(l2));
                    liste_attente = fusionner_listes(&l1, &l2);
                    SetLog(logMsg);
                    break;
                }
                case ID_BTN_FUSION: {
                    Patient *serviceB = NULL;
                    ajouter_patient_gui(&serviceB, 201, "Sami", "10:00", 1, "Cardio");
                    ajouter_patient_gui(&serviceB, 202, "Nadia", "10:15", 2, "Radiology");
                    liste_attente = fusionner_listes(&liste_attente, &serviceB);
                    SetLog("MERGED: Second department list (Sami ID 201, Nadia ID 202) merged without duplicates.");
                    break;
                }
                case ID_BTN_KIEME: {
                    Patient *p = rechercher_k_ieme_fin_ptr(liste_attente, k);
                    if (p) snprintf(logMsg, sizeof(logMsg), "k-TH FROM END (k=%d): [ID %d] %s (Urgency %d)", k, p->id, p->nom, p->niveau_urgence);
                    else snprintf(logMsg, sizeof(logMsg), "ERROR: Position k=%d is invalid or exceeds list length.", k);
                    SetLog(logMsg);
                    break;
                }
                case ID_BTN_DOUBLONS: {
                    int n = supprimer_doublons(&liste_attente);
                    snprintf(logMsg, sizeof(logMsg), "CLEANUP: %d duplicate(s) removed.", n);
                    SetLog(logMsg);
                    break;
                }
                case ID_BTN_STATS: {
                    int tot = 0, c1 = 0, c2 = 0, c3 = 0;
                    Patient *cur = liste_attente;
                    while (cur) {
                        tot++;
                        if (cur->niveau_urgence == 1) c1++;
                        else if (cur->niveau_urgence == 2) c2++;
                        else c3++;
                        cur = cur->suivant;
                    }
                    char freq[100];
                    urgence_plus_frequente_str(liste_attente, freq, sizeof(freq));
                    if (tot > 0) {
                        snprintf(logMsg, sizeof(logMsg),
                                 "STATISTICS: Waiting = %d | Treated/Admitted = %d\r\n"
                                 "Critical (1): %d (%.1f%%) | Urgent (2): %d (%.1f%%) | Normal (3): %d (%.1f%%)\r\n"
                                 "Most frequent urgency level: %s",
                                 tot, stats.nb_pris_en_charge, c1, (c1*100.0)/tot, c2, (c2*100.0)/tot, c3, (c3*100.0)/tot, freq);
                    } else {
                        snprintf(logMsg, sizeof(logMsg), "STATISTICS: Waiting = 0 | Treated/Admitted = %d", stats.nb_pris_en_charge);
                    }
                    SetLog(logMsg);
                    break;
                }
                case ID_BTN_SAVE: {
                    if (sauvegarder_donnees(liste_attente, stats, "patients.txt"))
                        SetLog("SAVED: Patient records exported to 'patients.txt'.");
                    else
                        SetLog("ERROR: Unable to write to 'patients.txt'.");
                    break;
                }
                case ID_BTN_LOAD: {
                    if (charger_donnees(&liste_attente, &stats, "patients.txt"))
                        SetLog("LOADED: Patient records restored from 'patients.txt'.");
                    else
                        SetLog("ERROR: File 'patients.txt' not found.");
                    break;
                }
                case ID_BTN_DEMO: {
                    ChargerExempleSujet();
                    SetLog("Official subject sample dataset reloaded (Sara, Lina, Amine, Ali, Yacine).");
                    break;
                }
                case ID_BTN_QUITTER: {
                    DestroyWindow(hwnd);
                    break;
                }
            }
            InvalidateRect(hwnd, NULL, FALSE); /* Redraw linked list */
            break;
        }

        case WM_DESTROY: {
            liberer_liste(&liste_attente); /* Complete memory deallocation */
            DeleteObject(hFontTitle);
            DeleteObject(hFontBold);
            DeleteObject(hFontNormal);
            PostQuitMessage(0);
            break;
        }

        default:
            return DefWindowProcA(hwnd, uMsg, wParam, lParam);
    }
    return 0;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    WNDCLASSA wc = {0};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "UrgencesGUI";
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);

    RegisterClassA(&wc);

    HWND hwnd = CreateWindowExA(0, "UrgencesGUI", "Hospital Emergency Management System - AMARA Ouail",
                                WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
                                CW_USEDEFAULT, CW_USEDEFAULT, 985, 595,
                                NULL, NULL, hInstance, NULL);

    ShowWindow(hwnd, nCmdShow);

    MSG msg = {0};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}