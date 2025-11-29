/*
ZAレベリング自動化スケッチ
キワミの受付の前で使うこと。
手持ちの左から1匹目をカイリュー、左から2匹目をイベルタルにしておくこと。
カイリューの技は、Aしんそく、Bたきのぼり、Yぶんまわす、Xアイアンヘッド。
イベルタルの技は、Aデスウィング、Bあくのはどう、Yねっぷう、Xきあいだま。
技は全てワザプラスが使えるようにしておくこと。
あらかじめ売却用アイテムを全て売却しておくこと。
ベンチで昼か夜にしてから行うこと。
所持金を最低10万以上にしておくこと。
*/
#include <NintendoSwitchControlLibrary.h>

// ===== クリア回数カウンタ =====
int cycleCount = 0;        // 10人倒して報酬を受け取ったら +1 する

// （オプション）何周ごとに売却するか。毎回なら 1 にする
const int SELL_EVERY = 10;  // 例: 1=毎周売却 / 3=3周ごとに売却

enum Move { MV_A, MV_B, MV_X, MV_Y };
uint16_t moveButton[] = { Button::A, Button::B, Button::X, Button::Y };


struct TrainerPlan {
  Move move[3];       //3匹ぶんの技
  int waitMs[4];      //撃破してから次の登場待ち(1匹目は長め)
  };


  

// ==== ローテーション設定の追加
const uint8_t MAX_ROT = 4;
uint8_t ROT_LEN[10][3] = {0};
Move ROT_MOVES[10][3][MAX_ROT];
bool ROT_PLUS [10][3][MAX_ROT];


// 10人分の発動する技(必要に応じて編集)
TrainerPlan plans[10] = {
  { {MV_A, MV_A, MV_X},{7300, 7300, 7700, 9000} },   //しんそく3回,ぶんまわすプラス1回,7000,8000
  { {MV_A, MV_A, MV_A},{7500, 7000, 7500, 9000} },   //しんそく3回
  { {MV_X, MV_X, MV_X},{7300, 9000, 1500, 10000} },   //アイアンヘッド2回、しんそく1回,デスウィング1回,7000,7000
  { {MV_A, MV_A, MV_A},{7800, 9000, 9500, 10000} },   //デスウィング3回
  { {MV_A, MV_B, MV_B},{8000, 9000, 9500, 10000} },   //デスウィング1回悪の波動2回
  { {MV_Y, MV_Y, MV_Y},{7500, 11000, 4000, 10000} },   //ねっぷうプラス2回、デスウィングプラス1回、悪の波動プラス1回,7000,6000
  { {MV_A, MV_A, MV_X},{7300, 8200, 7000, 10000} },   //たきのぼり1回、しんそく3回,7500
  { {MV_A, MV_B, MV_B},{7500, 1700, 8800, 10200} },   //しんそく1回、悪の波動2回
  { {MV_A, MV_B, MV_A},{7500, 8800, 9000, 9500} },   //デスウィング2回,あくのはどう1回
  { {MV_X, MV_Y, MV_X},{7500, 9500, 10000, 11500} },   //ねっぷう1回,きあいだま2回
};

// ── 交代操作（既に入れていれば再掲不要）
const int SWITCH_HAT_MS     = 500;
const int SWITCH_FREEZE_MS  = 3500;  // 交代後の“受付無効”吸収

// ===== castBurstRot 関数
void castBurstRot(
  int trainerIndex, int slotIndex,
  Move defaltMove, bool defaltUsePlus,
  uint8_t totalHits
){
  uint8_t len = ROT_LEN[trainerIndex][slotIndex];
  for(uint8_t i=0; i<totalHits; ++i){
    Move mv = (len > 0 ) ? ROT_MOVES[trainerIndex][slotIndex][i % len] : defaltMove;
    bool useP= (len > 0 ) ? ROT_PLUS [trainerIndex][slotIndex][i % len] : defaltUsePlus;
    if(useP) castMoveWIthPlus(mv);
    else     castMove(mv);

    if (i + 1 < totalHits) {
      extern uint16_t INTER_HIT_GAP[10][3];  // どこかで {0} 初期化しておく
      uint16_t gap = INTER_HIT_GAP[trainerIndex][slotIndex];
      if (gap) delay(gap); // ← msは“指定したときだけ”入る
    }
  }
}

// trainerIndex ごと × 3匹目までの各スロットで、PLUSを使うか
// 例：4人目(=index 3)の1匹目だけPLUSを使う → true,false,false
bool USE_PLUS[10][3] = {
  {false,false,true}, // 1人目
  {false,false,false}, // 2人目
  {true,true,true}, // 3人目
  {false,false,false}, // 4人目 ← 今までの「デリバード対策」をここで表現
  {false,false,false}, // 5人目
  {true,true,true}, // 6人目
  {true,false,false}, // 7人目
  {false,false,false}, // 8人目
  {false,false,false}, // 9人目 ← 例：2匹目で強化したいならここをtrue
  {true,true,false }  // 10人目 ← 例：3匹目で強化したい
};

// 何回撃つか（従来の“2連/5連”などをスロット別に）
uint8_t REPEAT[10][3] = {
  {2,2,2}, // 1人目（例）
  {2,2,5}, // 2人目
  {2,2,5}, // 3人目
  {2,4,5}, // 4人目（デリバードでも基本回数はここで管理）
  {4,4,5}, // 5人目
  {4,4,5}, // 6人目
  {4,3,5}, // 7人目
  {4,2,5}, // 8人目
  {4,4,5}, // 9人目
  {4,4,5}  // 10人目
};

void quickSwitch(bool toRight){
  pushHat(toRight ? Hat::RIGHT : Hat::LEFT, SWITCH_HAT_MS, 1);
  delay(500);
  pushHat(Hat::UP, SWITCH_HAT_MS, 1);
  delay(SWITCH_FREEZE_MS);
}

// ── 交代イベント：trainerIndex(0始まり), slotIndex(0=1匹目,1=2匹目,2=3匹目), toRight
struct SwitchEvent { int t; int s; bool toRight; };

// ★ ここを編集するだけで交代ポイントを変えられる
// 1回目：4人目の1匹目の直前（右→上）…確定
// 2回目：★どちらかを採用（下の A or B を使い分け）
// 3回目：8人目の2匹目の直前（右→上）…確定
// 例A) 2回目 = 6人目の3匹目の直前（左→上）
SwitchEvent SWITCHES[] = {
  {2, 1, true },  // 3人目 2匹目 前 / 右　イベルタルに交代
  {5, 1, false},  // 6人目 2匹目 前 / 左  カイリューに交代
  {7, 0, true },  // 8人目 1匹目 前 / 右　イベルタルに交代
};
// 例B) 2回目 = 7人目の1匹目の直前（左→上）にしたい場合は↑の {5,2,false} を {6,0,false} に変える

const int SWITCHES_COUNT = sizeof(SWITCHES)/sizeof(SWITCHES[0]);

// 技を出す“直前”に呼ぶ：該当なら交代してから続行
void maybeSwitchBefore(int trainerIndex, int slotIndex){
  for(int i=0;i<SWITCHES_COUNT;i++){
    if (SWITCHES[i].t == trainerIndex && SWITCHES[i].s == slotIndex){
      quickSwitch(SWITCHES[i].toRight);
      break;
    }
  }
}

void pressA(int n,  int intervalMs){ 
  for(int i=0;i<n;i++) pushButton(Button::A, intervalMs); 
  }

void pressZL(int n,  int intervalMs){ 
  for(int i=0;i<n;i++) pushButton(Button::ZL, intervalMs); 
  }  
  
void talkReception(){ 
  pressA(15, 800);
  }
  

// 基本操作
void castMove(Move m){
  uint16_t btn = moveButton[m];
  pushButton(Button::L,1);
  tiltRightStick(Stick::MIN, Stick::NEUTRAL,30);
  SwitchControlLibrary().pressButton(Button::ZL); 
  SwitchControlLibrary().sendReport();
  delay(700); 
  SwitchControlLibrary().pressButton(btn); 
  SwitchControlLibrary().sendReport();
  delay(300);
  SwitchControlLibrary().releaseButton(Button::ZL); 
  SwitchControlLibrary().releaseButton(btn); 
  SwitchControlLibrary().sendReport();
  delay(220);
}

// 基本操作(スターミー専用)
void castMovester(Move m){
  uint16_t btn = moveButton[m];
  pushButton(Button::L,1);
  tiltRightStick(Stick::MIN, Stick::NEUTRAL,30);
  SwitchControlLibrary().pressButton(Button::ZL); 
  SwitchControlLibrary().sendReport();
  delay(200); 
  SwitchControlLibrary().pressButton(btn); 
  SwitchControlLibrary().sendReport();
  delay(200);
  SwitchControlLibrary().releaseButton(Button::ZL); 
  SwitchControlLibrary().releaseButton(btn); 
  SwitchControlLibrary().sendReport();
  delay(220);
}

// 特殊版:＋追加版
void castMoveWIthPlus(Move m){
  uint16_t btn = moveButton[m];
  pushButton(Button::L,1);
  tiltRightStick(Stick::MIN, Stick::NEUTRAL,30);
  SwitchControlLibrary().pressButton(Button::ZL); 
  SwitchControlLibrary().sendReport();
  delay(700); 
  SwitchControlLibrary().pressButton(Button::PLUS); 
  SwitchControlLibrary().sendReport();
  delay(200); 
  SwitchControlLibrary().releaseButton(Button::PLUS); 
  SwitchControlLibrary().sendReport();
  delay(200); 
  SwitchControlLibrary().pressButton(btn); 
  SwitchControlLibrary().sendReport();
  delay(200);
  SwitchControlLibrary().releaseButton(Button::ZL); 
  SwitchControlLibrary().releaseButton(btn); 
  SwitchControlLibrary().sendReport();
  delay(220);
}

void castBurst(Move mv, bool usePlus, uint8_t times){
  for(uint8_t i=0;i<times;i++){
    if(usePlus) castMoveWIthPlus(mv);  // ← 既存の関数名そのまま
    else        castMove(mv);
  }
}



// 追加：登場遷移の保険
static const uint16_t TRANSITION_PAD_MS = 0;  // 必要なら 1200〜2500で調整
// 戦闘1人ぶんを処理する本体。
// p … そのトレーナー用の基本プラン（技・待機時間）
// idleBeforeMs … バトル開始直後の演出を待つ時間（入口の“長い待ち”）
// t … 何人目のトレーナーか（0=1人目, 2=3人目, 5=6人目 …）
void fightOneTrainer(const TrainerPlan& p, int idleBeforeMs, int t){
  // 入口：対戦開始のカットシーン吸収＋会話スキップ
  delay(idleBeforeMs);
  pressA(5, 500);

  // ─────────────────────────────
  // 例外トレーナー①：1人目（t==0）
  if (t == 0){
    // 1匹目ウツボット
    maybeSwitchBefore(t, 0);
    delay(p.waitMs[0]);          // 1匹目の“登場演出待ち”。※ここはゼロにしない
    castMove(MV_A);              // 通常（非PLUS）でA技
    castMove(MV_A);              // 通常（非PLUS）でA技
    //2匹目ペンドラー
    delay(p.waitMs[1]);          // 2匹目の登場演出
    castMove(MV_A);              // 非PLUSのA
    castMove(MV_A);              // 通常（非PLUS）でA技
    //3匹目ダストダス
    delay(p.waitMs[2]);          // 3匹目の登場演出
    castMoveWIthPlus(MV_Y);      // 1発目はPLUS併用のY（非ワンパン）
    delay(2370);                 // 次へは短め5秒でテンポ良く
    castMove(MV_A);              // 2発目でトドメ
    // 戦闘の締め：戦闘後の演出用の独立wait（p.waitMs[3]）→ 会話送り
    delay(p.waitMs[3]);
    pressA(4, 200);
    return;                      // ★例外処理はここで終了（下の通常ルートへ行かない）
  }

  // ─────────────────────────────
  // 例外トレーナー②：3人目（t==2）
  if (t == 2){
    // 1匹目メレシー
    maybeSwitchBefore(t, 0);
    delay(p.waitMs[0]);
    castMove(MV_X);  //アイアンヘッド
    castMove(MV_X);  //アイアンヘッド
    
    // 2匹目サーナイト
    delay(p.waitMs[1]);
    castMove(MV_X);  //アイアンヘッド 
    delay(4000);         
    maybeSwitchBefore(t, 1);
    
    // 3匹目ピクシー
    delay(p.waitMs[2]);
    castMoveWIthPlus(MV_Y);  //ねっぷう
    delay(4000);
    castMoveWIthPlus(MV_A);  //デスウィング
    castMoveWIthPlus(MV_A);  //デスウィング
    
    delay(p.waitMs[3]); pressA(4,200);
    return;
  }

  // ─────────────────────────────
  // 例外トレーナー③：4人目（t==3）
  if (t == 3){
    // 1匹目ボスゴドラ
    delay(p.waitMs[0]);
    maybeSwitchBefore(t, 0);
    castMove(MV_A);  //デスウィング
    castMove(MV_A);  //デスウィング
    
    // 2匹目オンバーン
    delay(p.waitMs[1]);
    castMove(MV_A);  //デスウィング
    castMove(MV_A);  //デスウィング
    
    // 3匹目ヤミラミ
    delay(p.waitMs[2]);
    // 右スティックを真下に0.2秒
    // x=NEUTRAL(128), y=MAX(255) が「下」
    tiltRightStick(Stick::NEUTRAL, Stick::MAX, 200);
    delay(500);
    castMove(MV_A);  //デスウィング
    castMove(MV_A);  //デスウィング
    
    delay(p.waitMs[3]); pressA(4,200);
    return;
  }

  // ─────────────────────────────
  // 例外トレーナー④：5人目（t==4）
  if (t == 4){
    // 1匹目ガルーラ
    delay(p.waitMs[0]);
    maybeSwitchBefore(t, 0);
    castMove(MV_A);  //デスウィング
    castMove(MV_A);  //デスウィング
    
    // 2匹目ゲンガー
    delay(p.waitMs[1]);
    castMove(MV_B);  //あくのはどう
    castMove(MV_B);  //あくのはどう
    
    // 3匹目ハガネール
    delay(p.waitMs[2] - 250);
    castMove(MV_B);  //あくのはどう
    castMove(MV_B);  //あくのはどう
    
    delay(p.waitMs[3]); pressA(4,200);
    return;
  }
  
  // ─────────────────────────────
  // 例外トレーナー⑤：6人目（t==5）
  // 例：1匹目 A → 2匹目 A → 3匹目 Y(PLUS)→A(PLUS)
  // ─────────────────────────────
  if (t == 5){
    // 1匹目ハッサム
    delay(p.waitMs[0]);
    castMoveWIthPlus(MV_Y);       //ねっぷう
    
    // 2匹目ルカリオ
    delay(p.waitMs[1]);           
    castMoveWIthPlus(MV_Y);       //ねっぷう
    delay(4500);
    maybeSwitchBefore(t, 1);
    
    // 3匹目：ギルガルド
    delay(p.waitMs[2]);
    castMove(MV_Y);       //ぶんまわす
    delay(2000);
    delay(p.waitMs[3]); pressA(4,200);
    return;
  }

  // 例外トレーナー⑥：7人目（t==6）
  if (t == 6){
    // 1匹目プテラ
    maybeSwitchBefore(t, 0);
    delay(p.waitMs[0] - 130);          // 1匹目の“登場演出待ち”。※ここはゼロにしない
    //castMoveWIthPlus(MV_A);      // しんそく
    castMove(MV_A);
    delay(2000);
    castMove(MV_B);              // たきのぼり
    
    //2匹目スターミー
    //delay(p.waitMs[1]);          
    delay(3500);                 //プテラワンパン対策なので、技連打
    castMovester(MV_A);              // しんそく
    castMovester(MV_A);              // しんそく
    castMovester(MV_A);              // しんそく
    castMovester(MV_A);              // しんそく
    castMovester(MV_A);              // しんそく
    castMovester(MV_A);              // しんそく
    castMovester(MV_A);              // しんそく
    castMovester(MV_A);              // しんそく
    castMovester(MV_A);              // しんそく
    castMovester(MV_A);              // しんそく
    
    
    //3匹目ユキメノコ
    //delay(p.waitMs[2]);        
    delay(2500);                 //プテラワンパン対策なので、技連打
    castMove(MV_X);              // アイアンヘッド
    castMove(MV_X);              // アイアンヘッド
    castMove(MV_X);              // アイアンヘッド
    castMove(MV_X);              // アイアンヘッド
    castMove(MV_X);              // アイアンヘッド
    castMove(MV_X);              // アイアンヘッド
    castMove(MV_X);              // アイアンヘッド
    
    // 戦闘の締め：戦闘後の演出用の独立wait（p.waitMs[3]）→ 会話送り
    delay(p.waitMs[3]);
    pressA(4, 200);
    return;                      // ★例外処理はここで終了（下の通常ルートへ行かない）
  }

  // 例外トレーナー⑦：8人目（t==7）
  // 例：1匹目 A → 2匹目 A → 3匹目 Y(PLUS)→A(PLUS)
  // ─────────────────────────────
  if (t == 7){
    // 1匹目アーボック
    delay(p.waitMs[0] - 300);
    castMove(MV_A);       //しんそく
    delay(2500);              //交代の待機
    maybeSwitchBefore(t, 0);  //イベルタルに交代
    
    // 2匹目ゴーゴート
    delay(p.waitMs[1] - 130);
    castMove(MV_A);  //デスウィング
    
    // 3匹目ロズレイド
    delay(p.waitMs[2] - 130);
    castMove(MV_A);  //しんそく
    castMove(MV_A);  //しんそく
    
    delay(p.waitMs[3]); pressA(4,200);
    return;
  }

// 例外トレーナー⑧：9人目（t==8）
  if (t == 8){
    // 1匹目ギャラドス
    delay(p.waitMs[0]);
    castMove(MV_A);  //デスウィング
    castMove(MV_A);  //デスウィング
    
    // 2匹目カイリュー
    delay(p.waitMs[1] - 450);
    castMovester(MV_B);  //あくのはどう
    castMovester(MV_B);  //あくのはどう
    
    // 3匹目ドラミドロ
    delay(p.waitMs[2] - 250);
    castMove(MV_A);  //デスウィング
    castMove(MV_A);  //デスウィング
    
    delay(p.waitMs[3]); pressA(4,200);
    return;
  }
  
  // ─────────────────────────────
  // 通常トレーナー（配列プランをそのまま使う標準ルート）
  //   1匹目：指定技×2（確実に当てる）
  //   2匹目：指定技×2（遷移パッドで暴発防止）
  //   3匹目：指定技×3（硬い想定）
  // ※必要ならREPEAT回数やPLUS版などに差し替えてOK
  // ─────────────────────────────

  // 1匹目
  delay(p.waitMs[0]);            // 1匹目の登場演出待ち（ここは0にしないのが吉）  
  maybeSwitchBefore(t, 0);       // 必要な交代ポイントならここで発動
  castMove(p.move[0]);           // 指定技（非PLUS）1発目
  castMove(p.move[0]);           // 念のため2発目（入力食われ回避の保険）

  // 2匹目
  delay(p.waitMs[1] - 450);            // 2匹目の登場演出待ち
  if (1 != 0){ maybeSwitchBefore(t, 1); } // スロットが変わる＝交代候補
  castMove(p.move[1]);           // 1発目
  castMove(p.move[1]);           // 2発目

  // 3匹目（やや硬い想定なので3連）
  delay(p.waitMs[2] - 250);            // 3匹目の登場演出
  if (2 != 1){ maybeSwitchBefore(t, 2); }
  castMove(p.move[2]);           // 1発目
  castMove(p.move[2]);           // 2発目
  castMove(p.move[2]);           // 3発目

  // 戦闘後：報酬・リザルトの待機を独立のスロットに逃がしてある（p.waitMs[3]）
  delay(p.waitMs[3]);
  pressA(4, 200);                // 終了メッセージ等のスキップ
}






// 売却ルート 第1フェーズ（プラス→Y→↓×4→A×4→10秒待機→Lスティック上4秒→A×2）
void doSellItemsPhaseA(){
  // 調整しやすい待機（安定重視。必要に応じて短縮OK）
  const int shortWait = 500;   // 「少し待機」
  const int aInterval = 250;   // A連打の基本間隔
  const int hatInterval = 200; // 十字キーの間隔

  //  プラスボタン
  pushButton(Button::PLUS, shortWait);

  //  少し待機
  delay(shortWait);

  //  Yボタン
  pushButton(Button::Y, shortWait);

  //  少し待機
  delay(shortWait);

  //  マイナスボタン1回
  pushButton(Button::MINUS, shortWait);

  //  十字キー下を2回
  pushHat(Hat::DOWN, hatInterval, 2);
  delay(shortWait);

  //  Aボタンを4回
  pushButton(Button::A, aInterval, 4);
  delay(shortWait);


  //  16秒待機（売却処理・遷移の待ち）
  delay(16000);

  //  アナログスティックを真上方向に4秒倒す（移動）
  //    左スティック: x=NEUTRAL(128), y=MIN(0) が「上」
  tiltLeftStick(Stick::NEUTRAL, Stick::MIN, 4000);

  // （この先の手順があれば“続く”をここから追記）
}

// —— 売却ルート 第2フェーズ（ユーザー指定の続き手順を忠実に実装）
// 手順：↓×1 → A → ↓×1 → A → L → A → ←×1 → A×2(0.5s間隔) → B×6(0.5s間隔)
void doSellItemsPhaseB(){
  // PhaseAと揃える：全体テンポの“つまみ”
  const int shortWait  = 350;  // ちょい待ち
  const int longWait  = 1000;  // 長め待ち
  const int halfSec    = 500;  // 0.5秒
  const int hatInterval= 200;  // 十字キー間隔

  //  Aボタンを0.5秒間隔で2回
  pushButton(Button::A, longWait, 2);

  //  十字下 1回
  pushHat(Hat::DOWN, halfSec, 1);
  delay(longWait);

  //  A 1回
  pushButton(Button::A, shortWait,1);
  delay(longWait);


  //  十字下 1回
  pushHat(Hat::DOWN, halfSec, 1);
  delay(longWait);

  //  A 1回
  pushButton(Button::A, shortWait);
  delay(longWait);

  //  L 1回
  pushButton(Button::L, shortWait);
  delay(longWait);

  //  A 1回
  pushButton(Button::A, shortWait);
  delay(longWait);

  //  十字左 1回
  pushHat(Hat::LEFT, hatInterval, 1);
  delay(longWait);

  //  Aを1秒間隔で2回
  pushButton(Button::A, longWait, 2);

  //  Bを0.5秒間隔で8回
  pushButton(Button::B, longWait, 8);

  // （さらに続くならこの下に追記）
}

// —— 売却ルート 第3フェーズ（プラス→Y→マイナス→↑×4→A×2→移動処理）
void doSellItemsPhaseC(){
  // 共通テンポ設定
  const int shortWait   = 500;   // ちょい待機
  const int longWait  = 1000;  // 長め待ち
  const int hatInterval = 200;   // 十字キー間隔
  const int aInterval   = 250;   // Aボタン連打間隔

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
  
  //  十字上2回
  pushHat(Hat::UP, hatInterval, 2);
  delay(shortWait);

  //  Aボタン2回
  pushButton(Button::A, longWait, 2);
  delay(shortWait);

  //  16秒間待機
  delay(16000);

  //  左スティック真上（1秒）
  //     x=NEUTRAL(128), y=MIN(0) → 上方向
  tiltLeftStick(Stick::NEUTRAL, Stick::MIN, 1000);

  //  A 1回
  pushButton(Button::A, shortWait);
  
  //  10秒間待機
  delay(10000);

  //  右スティック真右（0.6秒）
  //     x=MAX(255), y=NEUTRAL(128) → 右方向
  tiltRightStick(Stick::MAX, Stick::NEUTRAL, 600);
  delay(shortWait);

  //  左スティックを一瞬真右（例：100msだけ倒す）
  tiltLeftStick(Stick::MAX, Stick::NEUTRAL, 100);
  delay(shortWait);

}

void doSellItems(){
  doSellItemsPhaseA();
  doSellItemsPhaseB();
  doSellItemsPhaseC();
}

//10秒間B連打(ロード後の掃除・復帰確認に使う)
void safeBeforeSwitch(){
  const uint32_t DURATION_MS = 10000;         //10秒
  const int PRESS_MS = 120;                   //Bボタンを押す時間
  const int GAP_MS =380;                      //押してからの待ち
                            
  uint32_t endAt = millis() + DURATION_MS;    
  while ((int32_t)(endAt - millis()) > 0){
    pushButton(Button::B, PRESS_MS);          //Bボタンを短時間押す
    delay(GAP_MS);                            //待機
  }
}


void setup() {
  //Switchに認識させる
  pushButton(Button::B, 5, 100);
}

void loop() {
  
  talkReception();  // 受付の人に話しかけてバトルを開始する処理

   // 10人分のトレーナーを順番に処理
  for (int t = 0; t < 10; ++t){
    fightOneTrainer(plans[t], 10000, t);  // ← 常にこれだけ
    //次のトレーナーのメッセージ送り
    delay(10000);
    pressA(5, 200);
  }

  // 全員倒した後の報酬・売却など
  pressA(14, 500);
  safeBeforeSwitch();
  
  //カイリューに交代
  pushHat(Hat::LEFT, SWITCH_HAT_MS, 1);
  delay(500);
  pushHat(Hat::UP, SWITCH_HAT_MS, 1);
  delay(3000);
  
  cycleCount++;

    // 🔺カウンタが上がったら売却（毎回なら SELL_EVERY=1）
  if (cycleCount % SELL_EVERY == 0){
    doSellItems();                         // フェーズA→B→Cを連続実行
    cycleCount = 0;                        //戦闘回数カウンタリセット
  }
}
