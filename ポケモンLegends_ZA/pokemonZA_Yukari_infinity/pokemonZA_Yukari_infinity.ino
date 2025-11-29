/**
* ポケモンZA、ユカリトーナメント自動化
* 
* 手持ちにAボタンにヘビーボンバーを割り当てたメタグロスを出せる状態にする
* ユカリに話しかけられる状態でマイコンを挿してスタート
* 
*/

#include <auto_command_util.h>

// ユカリトーナメントで戦闘を繰り返し。ヘビーボンバー連打で倒す
// ZL押しっぱなしだと2匹目以降がロックオンされないので、約1秒ごとにZLを押しなおす
void autobattleFutsu(){
    // ユカリトーナメント受付
    // ZLを押しっぱなしにしつつA連打
    SwitchController().pressButton(Button::ZL);
    pushButton(Button::A,100, 4);
    // ZLを離す（次のループで押しなおすことでロックオン）
    SwitchController().releaseButton(Button::ZL);
    delay(100);
    
    
    }
   

void setup(){
    // 最初の数回の入力はswitchが認識しない場合があるので、無駄打ちをしておく
    pushButton(Button::A, 500, 13);
}

void loop(){
    autobattleFutsu();
}
