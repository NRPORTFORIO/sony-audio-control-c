#include <stdio.h>
#include <stdbool.h>

// 1. 構造体の定義：複数の異なる型をまとめて音響機器の状態データとして集約
struct AudioControl {
    int volume;             // 音量レベル（0〜100）
    char sound_mode;        // 音質モード（'B':低音強調, 'C':クリアボイス, '3':3D立体音響）
    bool noise_canceling;   // ノイズキャンセリング機能（true: ON, false: OFF）
};

// 2. プロトタイプ宣言：ポインタ（アドレス）を介して構造体を扱う関数
void displayStatus(const struct AudioControl *config);
void adjustAudio(struct AudioControl *config);

int main(void) {
    struct AudioControl myEarphone = {30, 'C', false};
    
    printf("--- 【初期状態】ソニー音響機器 ステータス確認 ---\n");
    displayStatus(&myEarphone);

    adjustAudio(&myEarphone);

    printf("\n--- 【制御後】ソニー音響機器 ステータス更新 ---\n");
    displayStatus(&myEarphone);

    return 0;
}

// 3. 状態表示関数（constポインタによる読み取り専用アクセス：メモリ節約と安全性の確保）
void displayStatus(const struct AudioControl *config) {
    printf("現在の音量: %d\n", config->volume);
    printf("音質モード: ");
    switch (config->sound_mode) {
        case 'B': printf("Bass Booster (低音重視)\n"); break;
        case 'C': printf("Clear Voice (音声重視)\n"); break;
        case '3': printf("360 Reality Audio (3D立体音響モード)\n"); break;
        default:  printf("Unknown Mode\n"); break;
    }
    printf("ノイズキャンセリング: %s\n", config->noise_canceling ? "ON" : "OFF");
}

// 4. 音響制御関数（ポインタを介したアドレスの直接書き換え：高速なマイコン制御を想定）
void adjustAudio(struct AudioControl *config) {
    printf("\n[システム制御中...] センサ入力により3D立体音響およびノイキャンを自動ONにします。\n");
    config->volume = 65;                
    config->sound_mode = '3';           
    config->noise_canceling = true;     
}
