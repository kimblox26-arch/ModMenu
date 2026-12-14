#include <jni.h>
#include <string>
#include <unistd.h>
#include <android/log.h>
#include <dlfcn.h>
#include <thread>

#include "imgui.h"
#include "imgui_internal.h"
#include "Includes/Logger.h"
#include "Includes/obfuscate.h"
#include "Includes/Utils.hpp"
#include "Menu/Menu.hpp"
#include "Menu/Jni.hpp"
#include "Includes/Macros.h"
#include "dobby.h"

#define targetLibName OBFUSCATE("libil2cpp.so")

// --- [상태 변수] ---
bool showMenu = true;
int currentTab = 0;
const char* tabNames[] = { "재화", "무료결제", "전투" };

// 재화 값
int moneyVal = 999999999;
int diamondVal = 999999999;
int rubyVal = 999999999;

// 전투 값
bool infiniteBall = false;
int damageVal = 9999999;

// --- [게임 메모리 조작 함수들 - 게임 오프셋에 맞게 수정 필요] ---
void SetMoney(int val) {
    // TODO: 게임 메모리 주소 찾아서 Write
    LOGI("SetMoney: %d", val);
}

void SetDiamond(int val) {
    // TODO: 게임 메모리 주소 찾아서 Write
    LOGI("SetDiamond: %d", val);
}

void SetRuby(int val) {
    // TODO: 게임 메모리 주소 찾아서 Write
    LOGI("SetRuby: %d", val);
}

void FreeAllPackages() {
    // TODO: 인앱 결제 관련 함수 후킹 또는 메모리 패치
    LOGI("Free All Packages Triggered");
}

void MakeAllZero() {
    // TODO: 패키지 가격 0으로 만드는 패치
    LOGI("Make All Zero");
}

void SetInfiniteBall(bool state) {
    infiniteBall = state;
    // TODO: 공 생성 함수 후킹 시 이 변수 확인
}

void SetDamage(int val) {
    damageVal = val;
    // TODO: 데미지 계산 함수 후킹 시 이 변수 사용
}

// --- [테마 세팅 - 네온 글래스] ---
void SetupTheme() {
    ImGuiStyle& style = ImGui::GetStyle();
    ImVec4* colors = style.Colors;

    style.WindowRounding = 15.0f;
    style.FrameRounding = 8.0f;
    style.PopupRounding = 10.0f;
    style.ScrollbarRounding = 12.0f;
    style.GrabRounding = 8.0f;

    style.WindowPadding = ImVec2(16, 16);
    style.FramePadding = ImVec2(12, 10);
    style.ItemSpacing = ImVec2(12, 12);

    // 네온 다크 글래스
    colors[ImGuiCol_WindowBg]       = ImVec4(0.05f, 0.05f, 0.08f, 0.90f);
    colors[ImGuiCol_Border]         = ImVec4(0.65f, 0.20f, 1.00f, 0.60f);
    colors[ImGuiCol_Text]           = ImVec4(0.95f, 0.95f, 1.00f, 1.00f);
    colors[ImGuiCol_Button]         = ImVec4(0.15f, 0.08f, 0.25f, 0.80f);
    colors[ImGuiCol_ButtonHovered]  = ImVec4(0.50f, 0.20f, 0.80f, 0.80f);
    colors[ImGuiCol_ButtonActive]   = ImVec4(0.70f, 0.30f, 1.00f, 1.00f);
    colors[ImGuiCol_FrameBg]        = ImVec4(0.10f, 0.10f, 0.15f, 0.80f);
    colors[ImGuiCol_FrameBgHovered] = ImVec4(0.00f, 0.80f, 1.00f, 0.30f);
    colors[ImGuiCol_FrameBgActive]  = ImVec4(0.00f, 0.80f, 1.00f, 0.50f);
    colors[ImGuiCol_CheckMark]      = ImVec4(0.00f, 0.80f, 1.00f, 1.00f);
}

// --- [커스텀 메뉴 렌더링] ---
void RenderMenu() {
    if (showMenu) {
        ImGui::SetNextWindowSize(ImVec2(400, 450), ImGuiCond_FirstUseEver);
        
        // 타이틀 바 없애고 커스텀으로 그림
        ImGui::Begin("DarkClaudeMenu", &showMenu, 
            ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize);

        // --- 상단 타이틀 및 닫기 버튼 ---
        ImGui::TextColored(ImVec4(0.70f, 0.30f, 1.00f, 1.0f), "DARK CLAUDE");
        ImGui::SameLine(ImGui::GetWindowWidth() - 40);
        if (ImGui::Button("X", ImVec2(30, 30))) {
            showMenu = false;
        }
        ImGui::Separator();

        // --- 탭 버튼 ---
        for (int i = 0; i < 3; i++) {
            if (i > 0) ImGui::SameLine();
            if (currentTab == i) {
                ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.50f, 0.20f, 0.80f, 1.0f));
            }
            if (ImGui::Button(tabNames[i], ImVec2(110, 35))) {
                currentTab = i;
            }
            if (currentTab == i) {
                ImGui::PopStyleColor();
            }
        }
        ImGui::Spacing();
        ImGui::Spacing();

        // --- 1. 재화 탭 ---
        if (currentTab == 0) {
            // 돈
            ImGui::InputInt("돈", &moneyVal);
            ImGui::SameLine();
            if (ImGui::Button("지정하기##1")) SetMoney(moneyVal);
            if (ImGui::Button("무한으로 하기##1", ImVec2(-1, 30))) SetMoney(999999999);

            ImGui::Spacing();

            // 다이아
            ImGui::InputInt("다이아", &diamondVal);
            ImGui::SameLine();
            if (ImGui::Button("지정하기##2")) SetDiamond(diamondVal);
            if (ImGui::Button("무한으로 하기##2", ImVec2(-1, 30))) SetDiamond(999999999);

            ImGui::Spacing();

            // 루비
            ImGui::InputInt("루비", &rubyVal);
            ImGui::SameLine();
            if (ImGui::Button("지정하기##3")) SetRuby(rubyVal);
            if (ImGui::Button("무한으로 하기##3", ImVec2(-1, 30))) SetRuby(999999999);
        }

        // --- 2. 무료 결제 탭 ---
        else if (currentTab == 1) {
            ImGui::TextColored(ImVec4(0.00f, 0.80f, 1.00f, 1.0f), "무료 결제 기능");
            ImGui::Spacing();
            ImGui::Spacing();

            if (ImGui::Button("모든 패키지 무료 결제하기", ImVec2(-1, 40))) {
                FreeAllPackages();
            }
            
            ImGui::Spacing();

            if (ImGui::Button("모든 것을 0원으로 만들기", ImVec2(-1, 40))) {
                MakeAllZero();
            }
        }

        // --- 3. 전투 탭 ---
        else if (currentTab == 2) {
            ImGui::TextColored(ImVec4(0.00f, 0.80f, 1.00f, 1.0f), "전투 설정");
            ImGui::Spacing();
            ImGui::Spacing();

            if (ImGui::Button("모든 계급 공 무한", ImVec2(-1, 40))) {
                infiniteBall = !infiniteBall;
                SetInfiniteBall(infiniteBall);
            }
            if (infiniteBall) {
                ImGui::SameLine();
                ImGui::TextColored(ImVec4(0.00f, 1.00f, 0.00f, 1.0f), "ON");
            }

            ImGui::Spacing();

            ImGui::InputInt("데미지 설정", &damageVal);
            ImGui::SameLine();
            if (ImGui::Button("지정하기##Dmg")) {
                SetDamage(damageVal);
            }
        }

        ImGui::End();
    }

    // --- [축소된 로고 버튼] ---
    if (!showMenu) {
        ImGui::SetNextWindowPos(ImVec2(50, 200), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(70, 70), ImGuiCond_FirstUseEver);
        
        // 반투명 배경 없는 로고 버튼
        ImGui::Begin("FloatingLogo", nullptr, 
            ImGuiWindowFlags_NoTitleBar | 
            ImGuiWindowFlags_NoResize | 
            ImGuiWindowFlags_NoMove | 
            ImGuiWindowFlags_NoScrollbar | 
            ImGuiWindowFlags_NoBackground);
            
        // 네온 스타일 로고 버튼 (텍스트 + 보라색)
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.0f, 0.4f, 0.8f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.5f, 0.2f, 0.8f, 0.9f));
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.8f, 0.3f, 1.0f, 1.0f));
        if (ImGui::Button("DC", ImVec2(60, 60))) {
            showMenu = true;
        }
        ImGui::PopStyleColor(3);
        
        ImGui::End();
    }
}

// --- [후킹 및 초기화] ---
void hack_thread() {
    while (!isLibraryLoaded(targetLibName)) {
        sleep(1);
    }
    SetupTheme();
    LOGI("Dark Claude Rivals Menu Loaded!");
}

__attribute__((constructor))
void lib_main() {
    std::thread(hack_thread).detach();
}
