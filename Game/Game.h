#pragma once
#include "Level3DRender/LevelRender.h"
class Load;
class Rock;
class Result;
class HPUI;
class StaminaUI;
class GameCamera;
class Player;
class Stage01;
class GameClear;

//岩の構造体
//この中に岩のオブジェクトネームと座標をいれる用の変数を作る
//struct 作りたい並列のクラス + info
//{
//　　　この中に情報を入れる
//};
struct RockInfo
{
	std::string objectName;//オブジェクトネームをいれる用の変数
	Vector3 RockPosition = Vector3::Zero;//岩の位置を初期化する
};

//岩の構造体の一覧
const RockInfo RockInfoMations[] =
{
	{"Rock1",{0.0f,500.0f,0.0f}},
	{"Rock2",{ 300.0f,500.0f,0.0f     }},
	{"Rock3",{ -300.0f,500.0f,0.0f    }},
	{"Rock4",{ 0.0f,500.0f,300.0f     }},
	{"Rock5",{ 0.0f,500.0f,-300.0f    }},
	{"Rock6",{ 300.0f,500.0f,300.0f   }},
	{"Rock7",{ -300.0f,500.0f,300.0f  }},
	{"Rock8",{ 300.0f,500.0f,-300.0f  }},
	{"Rock9",{ -300.0f,500.0f,-300.0f }},
};

struct StageInfo
{
	std::string stageObjectName;
	Vector3 StagePosition = Vector3::Zero;
};

const StageInfo StageInfoMations[] =
{
		{"Stage1",{    0.0f, 0.0f,   0.0f  }},       //真ん中の座標。
		{"Stage2",{ 300.0f, 0.0f,   0.0f   }},       //右の座標。
		{"Stage3",{ -300.0f, 0.0f,   0.0f  }},       //左の座標。
		{"Stage4",{ 0.0f, 0.0f, 300.0f     }},       //真ん中から見て前の座標。
		{"Stage5",{ 0.0f, 0.0f, -300.0f    }},       //真ん中から見て後ろ方向の座標。
		{"Stage6",{ 300.0f, 0.0f,  300.0f  }},       //右斜め前の座標。
		{"Stage7",{ -300.0f, 0.0f, 300.0f  }},       //左斜め前の座標。
		{"Stage8",{ 300.0f, 0.0f, -300.0f  }},       //右斜め後ろの座標。
		{"Stage9",{ -300.0f, 0.0f, -300.0f }},       //左斜め後ろの座標。
};

class Game : public IGameObject
{
public:
	Game() {};
	~Game();
	bool Start()override;
	void Update();
	void Render(RenderContext& rc);

	void FadeIn()
	{
		m_state = enState_FadeIn;
	}

	void FadeOut()
	{
		m_state = enState_FadeOut;
	}
	float GetComponentAlpha() const
	{
		return m_currentAlpha;
	}
	enum EnState {
		enState_FadeIn,
		enState_FadeOut
	};

	EnState m_state = enState_FadeIn;
	float m_currentAlpha = 1.0f;                         //α値。
	LevelRender m_levelRender;
	//std::vector<Stage01*> m_stages;                      //stage。
	const float m_spawnInterval = 5.0f;                  //出現のスパン。
	float m_spawnTimer = 0.0f;                           //時間経過で出す用。
	Vector3 m_position = Vector3::Zero;                  //岩の座標に代入した変数。

	int rockIndex = 0;

	//位置記憶変数
	int m_locationMemoryVariable = 0;

	//ステージが死んだとき
	bool m_isStageDeth = false;
private:
	Player       *        m_player      = nullptr;//プレイヤー。
	SkyCube      *        m_skyCube     = nullptr;//空。
	GameCamera   *        m_gameCamera  = nullptr;//ゲームカメラ。
	//Stage01      *        m_stage       = nullptr;//ステージ1。
	StaminaUI    *        m_staminaUI     = nullptr;//スタミナ。
	HPUI         *        m_hp          = nullptr;//HP。
	Result       *        m_result      = nullptr;//リザルト。
	//Rock         *        m_rock        = nullptr;//岩。
	Load         *        m_load        = nullptr;//ロード。
	GameClear    *        m_gameClear   = nullptr;//ゲームクリア。
	SoundSource  *        m_gameBGM     = nullptr;
	SoundSource  *        m_gameOverSe  = nullptr;
	SoundSource  *        m_gameClearSe = nullptr;

	FontRender m_IndexFontRender;
	FontRender m_fontRender;
	FontRender m_timerRender;//時間のフォントレンダー。
	
	Vector3 m_pos = Vector3(500.0f, 520.0f, 0.0f);

	//float m_timer = 10.0f;                            
	float m_timer = 180.0f;                       //時間。
	//bool m_isHit = false;                         //キャラコンとゴーストが衝突してるかしてないか(フラグ)。

	//ベクトル・岩の座標。
	enum EnRock {
		enROCK1,
		enROCK2,
		enROCK3,
		enROCK4,
		enROCK5,
		enROCK6,
		enROCK7,
		enROCK8,
		enROCK9,
		enROCK_Num,
	};
	Rock* m_rock[enROCK_Num];

	enum EnStage {
		enStage,
		enStage2,
		enStage3,
		enStage4,
		enStage5,
		enStage6,
		enStage7,
		enStage8,
		enStage9,
		enStage_Num
	};
	Stage01* m_stages[enStage_Num];

	////岩の座標。
	//Vector3 m_spawnRockPos[enROCK_Num] = {
	//{ 0.0f,500.0f,0.0f       },
	//{ 300.0f,500.0f,0.0f     },
	//{ -300.0f,500.0f,0.0f    },
	//{ 0.0f,500.0f,300.0f     },
	//{ 0.0f,500.0f,-300.0f    },
	//{ 300.0f,500.0f,300.0f   },
	//{ -300.0f,500.0f,300.0f  },
	//{ 300.0f,500.0f,-300.0f  },
	//{ -300.0f,500.0f,-300.0f },
	//};

	float m_stageSpawnTimer = 0.0f;

};

