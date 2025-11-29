/*
 * 指定したワイルドゾーンの番号を入力するとそのワイルドゾーンに
 * ワープを繰り返します。
 * あらかじめベンチで時間の切り替えをしてください。
 * ワープ回数を設定するとその回数ワープをすると
 * ポケセンのベンチで時間の切り替えをします。
 */
#include <NintendoSwitchControlLibrary.h>
//ワープ先の指定 ワープさせたいエリアの番号を記入 例：エリア1なら1
const int wild_zone_number = 16;
//ベンチで時間リセットするワープの回数 時間切り替わり対策 30まで推奨
const int warp_limit = 20;
// 共通テンポ設定
const int shortWait   = 500;   // ちょい待機
const int longWait  = 1000;  // 長め待ち
const int hatInterval = 300;   // 十字キー間隔
const int aInterval   = 250;   // Aボタン連打間隔
const int longdelay =16000;    //初回ワープ後待機時間
const int shortdelay =10000;    //初回以外ワープ後待機時間

//通常エリアのエリアに入ってからの動作
void area_common(){
  
    //  左スティック真上（3秒）
    //     x=NEUTRAL(128), y=MIN(0) → 上方向
    tiltLeftStick(Stick::NEUTRAL, Stick::MIN, 3000);
  
    //  左スティック真下（3秒）
    //     x=NEUTRAL(128), y=MIN(0) → 下方向
    tiltLeftStick(Stick::NEUTRAL, Stick::MAX, 3000);
}

//エリア8の操作
void area_8(){
  
  //B押しっぱなし 
   SwitchControlLibrary().pressButton(Button::B); 
   SwitchControlLibrary().sendReport();
   //  左スティック真上（2秒）
   //     x=NEUTRAL(128), y=MIN(0) → 上方向
   tiltLeftStick(Stick::NEUTRAL, Stick::MIN, 2000);
   //Bを離す 
   SwitchControlLibrary().releaseButton(Button::B); 
   SwitchControlLibrary().sendReport();
   //  0.5秒間待機
  delay(500);
   //B押しっぱなし 
   SwitchControlLibrary().pressButton(Button::B); 
   SwitchControlLibrary().sendReport();
   //  左スティック真下（2秒）
   //     x=NEUTRAL(128), y=MIN(0) → 下方向
   tiltLeftStick(Stick::NEUTRAL, Stick::MAX, 2000); 
   //Bを離す 
   SwitchControlLibrary().releaseButton(Button::B); 
   SwitchControlLibrary().sendReport();
  
}

void area_19(){
  
    //  左スティック真上（2秒）
    //     x=NEUTRAL(128), y=MIN(0) → 上方向
    tiltLeftStick(Stick::NEUTRAL, Stick::MIN, 2000);
  
    //  左スティック真下（2秒）
    //     x=NEUTRAL(128), y=MIN(0) → 下方向
    tiltLeftStick(Stick::NEUTRAL, Stick::MAX, 2000);
}

// エリア関数ポインタテーブル
typedef void (*AreaHandler)();
const AreaHandler AREA_HANDLER[21] = {
  nullptr,
  area_common, area_common, area_common, area_common,
  area_common, area_common, area_common, area_8,
  area_common, area_common, area_common, area_common,
  area_common, area_common, area_common, area_common,
  area_common, area_common, area_19, area_common
};

void first_warp(){

  //  プラスボタン
  pushButton(Button::PLUS, shortWait);
  delay(shortWait);

  //  Yボタン
  pushButton(Button::Y, shortWait);
  delay(shortWait);

  //  マイナスボタン
  pushButton(Button::MINUS, shortWait);
  delay(shortWait);

  //  十字上 2回
  pushHat(Hat::UP, hatInterval, 2);
  delay(shortWait);

  //  A 1回
  pushButton(Button::A, shortWait);
  
  //  十字下ワイルドゾーンの番号-1回
  pushHat(Hat::DOWN, hatInterval, wild_zone_number - 1);
  delay(shortWait);

  //  Aボタン2回
  pushButton(Button::A, longWait, 2);
  delay(shortWait);

  //待機
  delay(longdelay);

  //  左スティック真上（1秒）
  //     x=NEUTRAL(128), y=MIN(0) → 上方向
  tiltLeftStick(Stick::NEUTRAL, Stick::MIN, 1000);

  //  A 1回
  pushButton(Button::A, shortWait);
  
  //  2秒間待機
  delay(2000);

  if(AREA_HANDLER[wild_zone_number]){
    AREA_HANDLER[wild_zone_number]();
  } else {
    area_common();
  }
  
  //  A 1回
  pushButton(Button::A, shortWait);

  //  2秒間待機
  delay(2000);

}  

void warp(){

  //  プラスボタン
  pushButton(Button::PLUS, shortWait);
  delay(shortWait);

  //  Yボタン
  pushButton(Button::Y, shortWait);
  delay(shortWait);
  
  //  十字下バトルゾーンの番号-1回
  pushHat(Hat::DOWN, hatInterval, wild_zone_number - 1);
  delay(shortWait);

  //  Aボタン2回
  pushButton(Button::A, longWait, 2);
  delay(shortWait);

  //待機
  delay(shortdelay);

  //  左スティック真上（1秒）
  //     x=NEUTRAL(128), y=MIN(0) → 上方向
  tiltLeftStick(Stick::NEUTRAL, Stick::MIN, 1000);

  //  A 1回
  pushButton(Button::A, shortWait);
  
  //  2秒間待機
  delay(2000);

  if(AREA_HANDLER[wild_zone_number]){
    AREA_HANDLER[wild_zone_number]();
  } else {
    area_common();
  }
 
  //  A 1回
  pushButton(Button::A, shortWait);

  //  2秒間待機
  delay(2000);

}  

void timereset(){

  //  プラスボタン
  pushButton(Button::PLUS, shortWait);
  delay(shortWait);

  //  Yボタン
  pushButton(Button::Y, shortWait);
  delay(shortWait);

  //  マイナスボタン
  pushButton(Button::MINUS, shortWait);
  delay(shortWait);

  //  十字下 2回
  pushHat(Hat::DOWN, hatInterval, 2);
  delay(shortWait);

  //  A 1回
  pushButton(Button::A, shortWait);
  
  //  十字下1回
  pushHat(Hat::DOWN, hatInterval, 1);
  delay(shortWait);

  //  Aボタン2回
  pushButton(Button::A, longWait, 2);
  delay(shortWait);

  //  16秒間待機
  delay(longdelay);

  //  左スティックを真左（例：700msだけ倒す）
  tiltLeftStick(Stick::MIN, Stick::NEUTRAL, 700);
  delay(shortWait);

  //  左スティックを真上（例：200msだけ倒す）
  tiltLeftStick(Stick::NEUTRAL, Stick::MIN, 200);
  delay(shortWait);

  //  A 10回
  pushButton(Button::A, shortWait ,10);

  //  30秒間待機
  delay(30000);
}

void setup() {
  //Switchに認識させる
  pushButton(Button::B, 5, 100);

}

void loop() {

  static int warp_cnt = 0;

  if(warp_cnt == 0){
    first_warp();
    warp_cnt++;
  }
  else{
    warp();
    warp_cnt++;
  }
  
  
  if(warp_cnt == warp_limit){
    timereset();
    warp_cnt = 0;
  }
  
}
