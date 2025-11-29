/*
 * 指定した道具を買いたい個数購入するスクリプト
 * たまや、いしや、ミント、きのみ、戦闘用道具を購入します。
 * 付属のアイテムの一覧を参考にShopConfig SHOP_SETTINGSのIndexを編集して下さい。
 * あらかじめ時間を昼にしておいて下さい。
 * メッセージの速度ををはやいにして、オフラインで実行してください。
 * 
 */

#include <NintendoSwitchControlLibrary.h> 

// 共通テンポ設定
const int shortWait   = 500;   // ちょい待機
const int semilongwait = 1200; //中間待機
const int longWait  = 1500;  // 長め待ち
const int hatInterval = 300;   // 十字キー間隔
const int aInterval   = 250;   // Aボタン連打間隔
const int longdelay =15000;    //初回ワープ後待機時間
const int shortdelay =10000;    //初回以外ワープ後待機時間

// どのお店に行くかを識別するID
enum ShopId {
  SHOP_NONE = 0,    //なし

  SHOP_TAMAYA = 1,  //たまや
  SHOP_ISHIYA,      //いしや

  SHOP_MINT_1,      //ミント屋1
  SHOP_MINT_2,      //ミント屋2
  SHOP_MINT_3,      //ミント屋3
  SHOP_MINT_4,      //ミント屋4

  SHOP_FRUIT_1,     //きのみ屋1
  SHOP_FRUIT_2,     //きのみ屋2
  SHOP_FRUIT_3,     //きのみ屋3
  SHOP_FRUIT_4,     //きのみ屋4
  SHOP_FRUIT_5,     //きのみ屋5

  SHOP_BATTLE_1,    //戦闘用アイテム屋1
  SHOP_BATTLE_2,    //戦闘用アイテム屋2
};

const int SHOP_COUNT = 13;

// 1回で最大何種類のアイテムを買うか
const int MAX_ITEMS_PER_SHOP = 18; 

// アイテム設定を保持する構造体
struct ItemConfig {
  int itemIndex; // 購入するアイテムの位置 (1から開始。0は購入しない)
};

// お店ごとの設定構造体
struct ShopConfig {
  bool isEnabled;      
  ItemConfig items[MAX_ITEMS_PER_SHOP]; 
};

// ★★★ ここを設定するだけで動作が変わる ★★★
//※購入する個数
const int COMMON_BUY_COUNT = 900; 
const ShopConfig SHOP_SETTINGS[SHOP_COUNT + 1] = {
    // Index 0: SHOP_NONE (未使用)
    {false, {{0}, {0}, {0}, {0}, {0}}}, 

    // Index 1: SHOP_TAMAYA (たまや - ヒールボールから全10種)
    // たとえば、すべてのボールを買いたい場合 falseにするとお店で購入しない
    {false,  {{1}, {2}, {3}, {4}, {5}, {6}, {7}, {8}, {9}, {10}}}, 
    
    // Index 2: SHOP_ISHIYA (いしや - ほのおのいしから全13種)
    // たとえば、進化の石全種を買いたい場合
    {false,  {{1}, {2}, {3}, {4}, {5}, {6}, {7}, {8}, {9}, {10}, {0}, {0}, {0}}}, 

    // Index 3: SHOP_MINT_1 (ミント屋1 - さみしがりミントから全5種)
    {false,  {{2}, {0}, {0}, {0}, {0}}}, // すべて買う設定の例
    
    // Index 4: SHOP_MINT_2 (ミント屋2 - ずぶといミントから全5種)
    {false,  {{1}, {0}, {0}, {0}, {0}}}, // ひとまず無効設定の例
    
    // Index 5: SHOP_MINT_3 (ミント屋3 - ひかえめミントから全5種)
    {false,  {{1}, {4}, {0}, {0}, {0}}},

    // Index 6: SHOP_MINT_4 (ミント屋4 - おだやかミントから全5種)
    {false,  {{1}, {0}, {0}, {0}, {0}}},

    // Index 7: SHOP_FRUIT_1 (きのみ屋1 - オッカのみから全6種)
    {false,  {{1}, {2}, {3}, {4}, {5}, {6}}},

    // Index 8: SHOP_FRUIT_2 (きのみ屋2 - ビアーのみから全6種)
    {false,  {{1}, {2}, {3}, {4}, {5}, {6}}},

    // Index 9: SHOP_FRUIT_3 (きのみ屋3 - カシブのみから全6種)
    {false,  {{1}, {2}, {3}, {4}, {5}, {6}}},

    // Index 10: SHOP_FRUIT_4 (きのみ屋4 - オレンのみから全7種)
    {false,  {{1}, {2}, {3}, {4}, {5}, {6}, {7}}},

    // Index 11: SHOP_FRUIT_5 (きのみ屋5 - ザロクのみから全6種)
    {true,  {{1}, {2}, {3}, {4}, {5}, {6}}},

    // Index 11: SHOP_BATTLE_1 (戦闘用アイテム屋1 - ぎんのこなから全18種)
    {false,  {{1}, {3}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}}},

    // Index 12: SHOP_BATTLE_2 (戦闘用アイテム屋2 - しろいこなから全18種)
    {false,  {{2}, {7}, {11}, {12}, {15}, {17}, {18}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}}},
};



void warp_bazaar(){

  //  プラスボタン
  pushButton(Button::PLUS, shortWait);
  delay(shortWait);

  //  Yボタン
  pushButton(Button::Y, shortWait);
  delay(shortWait);

  //  マイナスボタン
  pushButton(Button::MINUS, shortWait);
  delay(shortWait);

  //  十字下 3回
  pushHat(Hat::DOWN, hatInterval, 3);
  delay(shortWait);

  //  A 1回
  pushButton(Button::A, shortWait);
  
  //  十字下 8回
  pushHat(Hat::DOWN, hatInterval, 8);
  delay(shortWait);

  //  Aボタン2回
  pushButton(Button::A, longWait, 2);
  delay(shortWait);

  //待機
  delay(longdelay);

} 

void warp_ball(){

  //  プラスボタン
  pushButton(Button::PLUS, shortWait);
  delay(shortWait);

  //  Yボタン
  pushButton(Button::Y, shortWait);
  delay(shortWait);

  //  マイナスボタン
  pushButton(Button::MINUS, shortWait);
  delay(shortWait);

  //  十字下 1回
  pushHat(Hat::DOWN, hatInterval, 1);
  delay(shortWait);

  //  A 1回
  pushButton(Button::A, shortWait);
  
  //  十字上 4回
  pushHat(Hat::UP, hatInterval, 4);
  delay(shortWait);

  //  Aボタン2回
  pushButton(Button::A, longWait, 2);
  delay(shortWait);

  //待機
  delay(longdelay);

} 

//ポケセンローズにワープ
void warp_fruits_4(){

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
  
  //  十字下 3回
  pushHat(Hat::DOWN, hatInterval, 3);
  delay(shortWait);

  //  Aボタン2回
  pushButton(Button::A, longWait, 2);
  delay(shortWait);

  //待機
  delay(longdelay);

}  

//カフェおとこまえにワープ
void warp_fruits_5(){
  
  //  プラスボタン
  pushButton(Button::PLUS, shortWait);
  delay(shortWait);

  //  Yボタン
  pushButton(Button::Y, shortWait);
  delay(shortWait);

  //  マイナスボタン
  pushButton(Button::MINUS, shortWait);
  delay(shortWait);

  //  十字下 3回
  pushHat(Hat::DOWN, hatInterval, 3);
  delay(shortWait);

  //  A 1回
  pushButton(Button::A, shortWait);
  
  //  十字上 8回
  pushHat(Hat::UP, hatInterval, 7);
  delay(shortWait);

  //  Aボタン2回
  pushButton(Button::A, longWait, 2);
  delay(shortWait);

  //待機
  delay(longdelay);
}

//ポケセンプランタンにワープ
void warp_stone(){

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
  
  //  十字下 2回
  pushHat(Hat::DOWN, hatInterval, 2);
  delay(shortWait);

  //  Aボタン2回
  pushButton(Button::A, longWait, 2);
  delay(shortWait);

  //待機
  delay(longdelay);

}  
//ラシーヌ工務店にワープ
void warp_builder(){

  //  プラスボタン
  pushButton(Button::PLUS, shortWait);
  delay(shortWait);

  //  Yボタン
  pushButton(Button::Y, shortWait);
  delay(shortWait);

  //  マイナスボタン
  pushButton(Button::MINUS, shortWait);
  delay(shortWait);

  //  十字下 1回
  pushHat(Hat::DOWN, hatInterval, 1);
  delay(shortWait);

  //  A 1回
  pushButton(Button::A, shortWait);
  
  //  十字下 4回
  pushHat(Hat::DOWN, hatInterval, 4);
  delay(shortWait);

  //  Aボタン2回
  pushButton(Button::A, longWait, 2);
  delay(shortWait);

  //待機
  delay(longdelay);

}

//方向転換用関数
void turnTo(uint8_t x, uint8_t y, int durationMs = 50, int afterDelay = 300) {
  // B は押さない（移動しないため）
  SwitchControlLibrary().releaseButton(Button::B);
  SwitchControlLibrary().sendReport();

  // 軽くスティック倒して方向だけ合わせる
  tiltLeftStick(x, y, durationMs);

  delay(afterDelay);
}

// 「B押しっぱ＋アナログ移動」をまとめた関数
// x , y : スティックの方向（Stick::NEUTRAL / MIN / MAX など）
// durationMs : その方向に何ミリ秒走るか
// afterDelay : 終了後の待機時間（デフォルト100ms）
void dashMove(uint8_t x, uint8_t y, int durationMs, int afterDelay = 300, int preDelay = 160) {

  // アナログスティックちょっと移動
  tiltLeftStick(x, y, 50);
  
  // B押しっぱなし
  SwitchControlLibrary().pressButton(Button::B);
  //SwitchControlLibrary().sendReport();

  // アナログスティック移動
  tiltLeftStick(x, y, durationMs);

  // Bを離す
  SwitchControlLibrary().releaseButton(Button::B);
  //SwitchControlLibrary().sendReport();

  delay(afterDelay);
}

//視点リセット関数
void resetCamera(int pressMs = 1, int afterDelay = 500) {
  pushButton(Button::L, pressMs);
  delay(afterDelay);
}

void move_to_bazaar_gate(){

  //右に向く
  turnTo(255, 128, 200);
  //下に向く
  turnTo(128, 255, 50);
  //視点をLでリセットする
  resetCamera();
  //3.7秒間真上にダッシュ
  dashMove(128, 0, 3700);
  //右に向く
  turnTo(255, 135, 50);
  //視点をLでリセットする
  resetCamera();
  //6.0秒間真上にダッシュ
  dashMove(128, 0, 6000);
  //左に向く
  turnTo(0, 128, 50);
  //視点をLでリセットする
  resetCamera();
  //0.6秒間真上にダッシュ
  dashMove(128, 0, 600);
  //左上に向く
  turnTo(0, 0, 50);
  //視点をLでリセットする
  resetCamera();
  //4.97秒間真上にダッシュ
  dashMove(128, 0, 4970);
  //右に向く
  turnTo(255, 128, 50);
  //視点をLでリセットする
  resetCamera();
  //1秒間真上にダッシュ
  dashMove(128, 0, 1000);
  //左に向く
  turnTo(0, 128, 50);
  //視点をLでリセットする
  resetCamera();
  //0.15秒間真上にダッシュ
  dashMove(128, 0, 150);
  //右ちょい下に向く
  turnTo(255, 135, 50);
  //視点をLでリセットする
  resetCamera();
}

void bazaar_wall_target(){
  
  //0.15秒間真上にダッシュ
  dashMove(128, 0, 150);
  //右に向く
  turnTo(255, 128, 50);
  //視点をLでリセットする
  resetCamera();
  //0.15秒間真上にダッシュ
  dashMove(128, 0, 150);
  //左ちょい下に向く
  turnTo(0, 145, 50);
  //視点をLでリセットする
  resetCamera(); 
}

//ミント屋2ときのみ屋1の間に移動
void move_to_mint_shop_2_and_shop_fruit_1(){

  //2.0秒間真上にダッシュ
  dashMove(128, 0, 2000);
}

//ミント屋3ときのみ屋2の間に移動
void move_to_mint_shop_3_and_shop_fruit_2(){

  //2.8秒間真上にダッシュ
  dashMove(128, 0, 2800);
  //右に向く
  turnTo(255, 128, 50);
  //視点をLでリセットする
  resetCamera();
  //1.5秒間真上にダッシュ
  dashMove(128, 0, 1500);
}

//ミント屋4ときのみ屋4の間に移動
void move_to_mint_shop_4_and_shop_fruit_3(){

  //0.9秒間真上にダッシュ
  dashMove(128, 0, 900);

}

//ラシーヌ工務店内に入って店員の前まで移動する
void into_the_builder(){

  //0.7秒間真上にダッシュ
  dashMove(128, 0, 700);
  // Aボタンで店に入る/NPCに話しかけてメニューを開く
  // (Aボタンを1回押して、確実に会話メニューに進める)
  pushButton(Button::A, 500); 
  //ローディング待機
  delay(10000);
  //0.5秒間真上にダッシュ
  dashMove(128, 0, 500);
  //右に向く
  turnTo(255, 128, 50);
  //視点をLでリセットする
  resetCamera();
  //0.85秒間真上にダッシュ
  dashMove(128, 0, 850);
  //左に向く
  turnTo(0, 128, 50);
  //視点をLでリセットする
  resetCamera();
  //1.6秒間真上にダッシュ
  dashMove(128, 0, 1600);
  
}

//店に行った時の動きをまとめた関数
typedef void (*ShopHandler)();

//たまやの関数
void shop_tamaya(){
   
    // 1. たまやのあるエリアにワープ
    warp_ball(); 
    
    // 2. 左スティックを真下に0.5秒移動 (Stick::NEUTRAL=128, Stick::MAX=255)
    // ※ tiltLeftStick(x, y, durationMs);
    dashMove(128, 255, 500); 

    // 3. 視点をLでリセットする（カメラリセット）
    resetCamera(); 
    
    // 4. turnTo関数で真右に向く (Stick::MAX=255, Stick::NEUTRAL=128)
    // ※ turnTo(x, y, durationMs);
    turnTo(255, 128, 50); 
    
    // 5. 視点をLでリセットする（カメラリセット）
    resetCamera(); 
    
    // 6. 左スティックを真上に6.7秒移動 (DashMoveを使用)
    // ※ dashMove(x, y, durationMs);
    // (Bボタンを押しながら上方向へ6.7秒間ダッシュ)
    dashMove(128, 0, 6700); 
    
    // 7. turnTo関数で真右に向く
    turnTo(255, 128, 50); 
    
    // 8. 視点をLでリセットする（カメラリセット）
    resetCamera(); 
    
    // 9. 左スティックを真上に1.0秒移動 (DashMoveを使用)
    dashMove(128, 0, 1000); 
    
    // 10. Aボタンで店に入る/NPCに話しかけてメニューを開く
    // (Aボタンを1回押して、確実に会話メニューに進める)
    pushButton(Button::A, 1000,3); 
    delay(longWait);
}

//いしやの関数
void shop_ishiya(){
  
  //ポケセンプランタンにワープ
  warp_stone();

  //真下に1.0秒移動
  dashMove(128, 255, 1000); 
  //視点をLでリセットする
  resetCamera();
  //右に向く
  turnTo(255, 135, 50);
  //視点をLでリセットする
  resetCamera();
  //真上に7.6秒ダッシュ
  dashMove(128, 0, 7600);   
  //右に向く
  turnTo(255, 128, 50);   
  //視点をリセットする
  resetCamera(); 
  //左スティックを真上に1.0秒移動 (DashMoveを使用)
  dashMove(128, 0, 1000); 
    
  // Aボタンで店に入る/NPCに話しかけてメニューを開く
  // (Aボタンを1回押して、確実に会話メニューに進める)
  pushButton(Button::A, 1000,3); 
  delay(longWait);
  
}
//ミント屋1の関数
void shop_mint_1(){
  
  //カフェ・かわいがりにワープ
  warp_bazaar();
  //ミント屋に向かう
  move_to_bazaar_gate();
  //壁で位置合わせ
  bazaar_wall_target();
  //0.5秒間真上にダッシュ
  dashMove(128, 0, 500);
  //左に向く
  turnTo(0, 128, 50);
  //視点をLでリセットする
  resetCamera();
  //0.3秒間真上にダッシュ
  dashMove(128, 0, 300);
  // Aボタンで店に入る/NPCに話しかけてメニューを開く
  // (Aボタンを1回押して、確実に会話メニューに進める)
  pushButton(Button::A, 1000,2); 
  delay(longWait);
  
}
//ミント屋2の関数
void shop_mint_2(){

  //カフェ・かわいがりにワープ
  warp_bazaar();
  //ミント屋に向かう
  move_to_bazaar_gate();
  //壁で位置合わせ
  bazaar_wall_target();
  //ミント屋2ときのみ屋1の間に移動
  move_to_mint_shop_2_and_shop_fruit_1();
  //左上に向く
  turnTo(0, 0, 50);
  //視点をLでリセットする
  resetCamera();
  //0.65秒間上にダッシュ
  dashMove(128, 0, 650);
  //視点をLでリセットする
  resetCamera();
  //左に向く
  turnTo(0, 144, 50);
  //視点をLでリセットする
  resetCamera();
  //0.3秒間真上にダッシュ
  dashMove(128, 0, 300);
  // Aボタンで店に入る/NPCに話しかけてメニューを開く
  // (Aボタンを1回押して、確実に会話メニューに進める)
  pushButton(Button::A, 1000,2); 
  delay(longWait);
  
}
//ミント屋3の関数
void shop_mint_3(){

  //カフェ・かわいがりにワープ
  warp_bazaar();
  //ミント屋に向かう
  move_to_bazaar_gate();
  //壁で位置合わせ
  bazaar_wall_target();
  //ミント屋3ときのみ屋2の間に移動
  move_to_mint_shop_3_and_shop_fruit_2();
  //左上に向く
  turnTo(0, 16, 50);
  //視点をLでリセットする
  resetCamera();
  //0.65秒間上にダッシュ
  dashMove(128, 0, 650);
  //左に向く
  turnTo(0, 128, 50);
  //視点をLでリセットする
  resetCamera();
  // Aボタンで店に入る/NPCに話しかけてメニューを開く
  // (Aボタンを1回押して、確実に会話メニューに進める)
  pushButton(Button::A, 1000,2); 
  delay(longWait);
}
//ミント屋4の関数
void shop_mint_4(){

  //カフェ・かわいがりにワープ
  warp_bazaar();
  //ミント屋に向かう
  move_to_bazaar_gate();
  //壁で位置合わせ
  bazaar_wall_target();
  //ミント屋3ときのみ屋2の間に移動
  move_to_mint_shop_3_and_shop_fruit_2();
  //ミント屋4ときのみ屋4の間に移動
  move_to_mint_shop_4_and_shop_fruit_3();
  //右上に向く
  turnTo(255, 64, 50);
  //視点をLでリセットする
  resetCamera();
  //1.5秒間真上にダッシュ
  dashMove(128, 0, 1500);
  // Aボタンで店に入る/NPCに話しかけてメニューを開く
  // (Aボタンを1回押して、確実に会話メニューに進める)
  pushButton(Button::A, 1000,2); 
  delay(longWait);
}

//きのみ屋1の関数
void shop_fruit_1(){

  //カフェ・かわいがりにワープ
  warp_bazaar();
  //ミント屋に向かう
  move_to_bazaar_gate();
  //壁で位置合わせ
  bazaar_wall_target();
  //ミント屋2ときのみ屋1の間に移動
  move_to_mint_shop_2_and_shop_fruit_1();
  //左下に向く
  turnTo(0, 240, 50);
  //視点をLでリセットする
  resetCamera();
  //0.35秒間真上にダッシュ
  dashMove(128, 0, 350);
  // Aボタンで店に入る/NPCに話しかけてメニューを開く
  // (Aボタンを1回押して、確実に会話メニューに進める)
  pushButton(Button::A, 1000,2); 
  delay(longWait);
}
//きのみ屋2の関数
void shop_fruit_2(){

  //カフェ・かわいがりにワープ
  warp_bazaar();
  //ミント屋に向かう
  move_to_bazaar_gate();
  //壁で位置合わせ
  bazaar_wall_target();
  //ミント屋3ときのみ屋2の間に移動
  move_to_mint_shop_3_and_shop_fruit_2();
  //左下に向く
  turnTo(0, 180, 50);
  //視点をLでリセットする
  resetCamera();
  //0.35秒間真上にダッシュ
  dashMove(128, 0, 350);
  // Aボタンで店に入る/NPCに話しかけてメニューを開く
  // (Aボタンを1回押して、確実に会話メニューに進める)
  pushButton(Button::A, 1000,2); 
  delay(longWait);
  
 
}
//きのみ屋3の関数
void shop_fruit_3(){

  //カフェ・かわいがりにワープ
  warp_bazaar();
  //ミント屋に向かう
  move_to_bazaar_gate();
  //壁で位置合わせ
  bazaar_wall_target();
  //ミント屋3ときのみ屋2の間に移動
  move_to_mint_shop_3_and_shop_fruit_2();
  //ミント屋4ときのみ屋3の間に移動
  move_to_mint_shop_4_and_shop_fruit_3();
  //左上に向く
  turnTo(64, 0, 50);
  //視点をLでリセットする
  resetCamera();
  //1.0秒間真上にダッシュ
  dashMove(128, 0, 1000);
  // Aボタンで店に入る/NPCに話しかけてメニューを開く
  // (Aボタンを1回押して、確実に会話メニューに進める)
  pushButton(Button::A, 1000,2); 
  delay(longWait);
  
}
//きのみ屋4の関数
void shop_fruit_4(){
  
  //ポケセンローズにワープ
  warp_fruits_4();
  //真下に1.1秒移動
  dashMove(128, 255, 1100); 
  //視点をLでリセットする
  resetCamera();
  //左に向く
  turnTo(0, 128, 50);
  //視点をLでリセットする
  resetCamera();
  //真上に1.45秒ダッシュ
  dashMove(128, 0, 1450);   
  //右に向く
  turnTo(255, 128, 50);   
  //視点をリセットする
  resetCamera(); 
  //真上に1.45秒ダッシュ
  dashMove(128, 0, 1450); 
    
  // Aボタンで店に入る/NPCに話しかけてメニューを開く
  // (Aボタンを1回押して、確実に会話メニューに進める)
  pushButton(Button::A, 1000,2); 
  delay(longWait);
  
}

//きのみ屋5の関数
void shop_fruit_5(){

  //カフェおとこまえにワープ
  warp_fruits_5();
  //真上に0.3秒ダッシュ
  dashMove(128, 0, 300);   
  //右に向く
  turnTo(255, 128, 50);   
  //視点をリセットする
  resetCamera(); 
  //真上に5.7秒ダッシュ
  dashMove(128, 0, 5700); 
  //左に向く
  turnTo(0, 128, 50);
  //視点をLでリセットする
  resetCamera();
  //真上に0.3秒ダッシュ
  dashMove(128, 0, 300); 
  // Aボタンで店に入る/NPCに話しかけてメニューを開く
  // (Aボタンを1回押して、確実に会話メニューに進める)
  pushButton(Button::A, 1000,2); 
  delay(longWait);
  
}

//戦闘用アイテム屋1の関数
void shop_battle_1(){

  //ラシーヌ工務店にワープ
  warp_builder();
  //ラシーヌ工務店内に入って店員の前まで移動する
  into_the_builder();
  //左上に向く
  turnTo(0, 0, 50);
  //視点をLでリセットする
  resetCamera();
  // Aボタンで店に入る/NPCに話しかけてメニューを開く
  // (Aボタンを1回押して、確実に会話メニューに進める)
  pushButton(Button::A, 2000,2); 
  delay(longWait);
}
//戦闘用アイテム屋2の関数
void shop_battle_2(){

  //ラシーヌ工務店にワープ
  warp_builder();
  //ラシーヌ工務店内に入って店員の前まで移動する
  into_the_builder();
  //右上に向く
  turnTo(255, 0, 50);
  //視点をLでリセットする
  resetCamera();
  // Aボタンで店に入る/NPCに話しかけてメニューを開く
  // (Aボタンを1回押して、確実に会話メニューに進める)
  pushButton(Button::A, 2000,2); 
  delay(longWait);
}

// ID → 関数 の対応表
const ShopHandler SHOP_HANDLER[SHOP_COUNT + 1] = {
  0,        // 0番は空箱（使わない）
  shop_tamaya,    // 1
  shop_ishiya,    // 2
  shop_mint_1,    // 3
  shop_mint_2,    // 4
  shop_mint_3,    // 5
  shop_mint_4,    // 6
  shop_fruit_1,   // 7
  shop_fruit_2,   // 8
  shop_fruit_3,   // 9
  shop_fruit_4,   // 10
  shop_fruit_5,   // 11
  shop_battle_1,  // 12
  shop_battle_2   // 13
};
  
// どのお店を有効にするかのフラグ配列
bool SHOP_ENABLED[SHOP_COUNT + 1] = {
  false,  // 0番は未使用

  true,   // 1: たまや
  true,   // 2: いしや

  true,   // 3: ミント1
  true,   // 4: ミント2
  true,   // 5: ミント3
  true,   // 6: ミント4

  true,   // 7: きのみ1
  true,   // 8: きのみ2
  true,   // 9: きのみ3
  true,   // 10: きのみ4
  true,   // 11: きのみ5

  true,   // 12: 戦闘アイテム1
  true    // 13: 戦闘アイテム2
};

//一気に複数購入が可能な店か判断する
bool is_bulk_shop(int shopId) {
    if (shopId == SHOP_TAMAYA || shopId == SHOP_ISHIYA) {
        return true;
    }
    return false;
}


// prevIndex: 前回購入したアイテムの位置 (初回は1)
// targetIndex: 今回購入したいアイテムの位置
int buyItemAndMove(int shopId, int prevIndex, int targetIndex) {
    
    // ---------------------------------------------------
    // 1. カーソル移動
    // ---------------------------------------------------

    // A. 単品購入店（ミント・きのみ・戦闘）の場合：
    // 「上」は押さない！ゲームが1番上に戻してくれていると信じて、「下」だけ押す！
    if (!is_bulk_shop(shopId)) {
        
        // プログラム上の「前の位置」は無視する。
        // 「今は絶対に1番目(Index 1)にいるはずだ」という前提で計算する。
        
        // ターゲットが1番目なら何もしない。
        // ターゲットが3番目なら、(3 - 1) = 2回 下へ押す。
        if (targetIndex > 1) {
            pushHat(Hat::DOWN, hatInterval, targetIndex - 1);
            delay(shortWait);
        }
        
        // ※ ここで UP キーは絶対に押さない！ループ事故を防ぐため！
    } 
    
    else {
        // バルク店（たまや・いしや）は今まで通りのスマートな計算
        int diff = targetIndex - prevIndex;
        int absDiff = abs(diff);
        
        if (absDiff > 0) {
            if (diff > 0) pushHat(Hat::DOWN, hatInterval, absDiff);
            else          pushHat(Hat::UP,   hatInterval, absDiff);
            delay(shortWait);
        }
    }

    // ---------------------------------------------------
    // 2. 購入フロー（ここは変更なし）
    // ---------------------------------------------------

    //戦闘用アイテム屋のみ待機時間が違うゲーフリのクソ仕様のせい
    if (shopId >= SHOP_BATTLE_1 && shopId <= SHOP_BATTLE_2){

      // 【1回目】アイテムを選択
      pushButton(Button::A, longWait,1);
      delay(longWait); 
      
      // 【2回目】個数決定
      pushButton(Button::A, longWait,1);
      delay(longWait);
  
      // 【3回目】購入確定
      pushButton(Button::A, longWait, 1); 
      delay(longWait);
      
    } 
    else if (is_bulk_shop(shopId)) {
      
      // 【1回目】アイテムを選択
      pushButton(Button::A, semilongwait,1);
  
      // 数量選択の分岐
      if (is_bulk_shop(shopId)) {
          if (COMMON_BUY_COUNT > 1) {
              pushHat(Hat::UP, hatInterval, COMMON_BUY_COUNT - 1); 
              delay(shortWait);
          }
      // 【2回目】個数決定,
      pushButton(Button::A, semilongwait,1);
      delay(shortWait);
      //【3回目】購入確定
      pushButton(Button::A, semilongwait,1);
      delay(shortWait);
      }
    }
    else {

      // 【1回目】アイテムを選択,【2回目】個数決定,【3回目】購入確定
      pushButton(Button::A, semilongwait,3);
    }

    
    

    // ---------------------------------------------------
    // 3. 店ごとの追加Aボタン対策
    // ---------------------------------------------------
    bool needExtraA = false;
    bool needExtraAPlus = false;
    bool needExtraB = false;
    if (shopId >= SHOP_MINT_1 && shopId <= SHOP_MINT_4) needExtraA = true;
    else if (shopId == SHOP_TAMAYA && COMMON_BUY_COUNT >= 10) needExtraA = true;

    if (needExtraA) {
        pushButton(Button::A, shortWait);
        delay(shortWait);
    }

    if (shopId >= SHOP_FRUIT_1 && shopId <= SHOP_FRUIT_5) needExtraAPlus = true;

    if (needExtraAPlus) {
        pushButton(Button::A, longWait,2);
        delay(shortWait);
    }

    if (shopId >= SHOP_BATTLE_1 && shopId <= SHOP_BATTLE_2) needExtraB = true;

    if (needExtraB) {
        delay(longWait);
        pushButton(Button::A, longWait,1);
        delay(longWait);
    }
    
    // ★★★ 戻り値 ★★★
    // ブルドーザー式は常に位置を再計算するので、戻り値は targetIndex でOK
    // （毎回上に戻すから、次回どこにいても関係ない）
    return targetIndex; 
}

void sleepGame() {
    holdButton(Button::HOME, 1500);
    holdButton(Button::A, 1500);
}

void setup() {
  pushButton(Button::B, 5, 100);
}

void loop() {
  
  
  // 1番目の店から最後の店まで順番に回る
  for (int id = 1; id <= SHOP_COUNT; ++id) {
    
    // 1. お店ごとの設定をチェック（無効ならスキップ）
    // ※ SHOP_SETTINGSの定義に合わせて構造体アクセスを修正
    // (貴方のコードで SHOP_ENABLED 配列を別途使っている場合はそちらに合わせてね。
    //  ここでは SHOP_SETTINGS[id].isEnabled を使う前提で書くわ)
    if (!SHOP_SETTINGS[id].isEnabled) continue;

    // 2. 関数ポインタを取得
    ShopHandler handler = SHOP_HANDLER[id];

    // ハンドラーが空でなければ実行
    if (handler != 0) {
        
        // ------------------------------------------------
        // Phase 1: 移動と会話
        // ------------------------------------------------
        handler();     // お店へ移動し、Aボタンを1回押す
        
        // ★重要: 会話が進み、メニューが完全に開くまで待機
        delay(2000);

        // ------------------------------------------------
        // Phase 2: 買い物ループ
        // ------------------------------------------------
        // 店が変わるたびに、カーソル位置を「1番目」にリセット
        int previousItemIndex = 1; 
        
        // [ループA: 設定されたアイテムの種類を巡回]
        for (int i = 0; i < MAX_ITEMS_PER_SHOP; i++) {
            
            // 買いたいアイテムの場所（インデックス）を取得
            int targetIndex = SHOP_SETTINGS[id].items[i].itemIndex; 
        
            // targetIndexが 0 でなければ（設定されていれば）購入処理へ
            if (targetIndex != 0) { 
                
                // ★購入回数の決定
                // バルク店(たまや/いしや)なら「1回(まとめて)」
                // 単体店(ミント等)なら「COMMON_BUY_COUNT回(繰り返して)」
                int repeatCount = is_bulk_shop(id) ? 1 : COMMON_BUY_COUNT;

                // [ループB: 必要回数分だけ購入を繰り返す]
                for (int r = 0; r < repeatCount; r++) {
                    
                    // 買い物処理を実行
                    // (IDを渡して、おまけスキップや数量選択を分岐させる)
                    previousItemIndex = buyItemAndMove(id, previousItemIndex, targetIndex);
                    
                    // 単体購入の連続実行時のための微調整（念のための待機）
                    if (repeatCount > 1) {
                        delay(500); 
                    }
                }
            }
        }
        
        // ------------------------------------------------
        // Phase 3: 退店処理
        // ------------------------------------------------
        // 買い物が全て終わったら、メニューを閉じて離脱
        
        // Aボタン連打で、残っているかもしれない会話（おまけ等）を飛ばす
        //pushButton(Button::A, shortWait, 3); 
        //delay(500);

        // Bボタン連打で、確実にメニューを閉じる
        pushButton(Button::B, longWait, 5); 
        
        // 次の店に行く前に少し待機
        delay(1000); 
    }
  }
  
  // 全店舗回り終わったら、Switchをスリープする
  pushButton(Button::X); 
  delay(3000);
  sleepGame();

  
}
