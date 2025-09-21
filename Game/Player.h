#pragma once
class Rock;
class StaminaUI;
class Game;
class Player:public IGameObject
{
public:
	Player();
	~Player();
	bool Start()override;
	void Update();
	void Move();
	void Rotation();
	void PlayAnimation();
	void ManageState();
	void Render(RenderContext& rc);

	//スタミナ計算。保持。
	void Stamin()
	{
		stamin -= minus;
		if (stamin < 0)
		{
			stamin = 0;
		}
	}

	float stamin    = 100.0f;    //現在のスタミン。
	float maxStamin = 100.0f;    //最大のスタミン。
	float minus     = 0.2f;     //スタミンの減少。

	/*float stamin    = 0.0f;
	float maxStamin = 0.0f;
	float max       = 0.0f;*/

	bool isDead    ()const   { return stamin <= 0; }
	//ゲット関数。
	float GetSt    ()const   { return stamin; }
	float GetMaxSt ()const   { return maxStamin; }
	float GetStamin()const   { return minus; }

	//ダメージ計算。保持。
	void Damage()
	{
		hp -= damage;
		if (hp < 0) {
			hp = 0;
		}
	}

	int hp     = 100;                                         //HP。
	int maxHp  = 100;                                         //最大体力。
	int damage = 20;                                          //ダメージ。

	//bool isDead()   const { return hp <= 0; }              //HPが0以下かの判定を返す。
	//ゲット関数。(外部から読み取り用)
	int  GetHP()     const { return hp; }                   //現在のHPを返す(整数値)。
	int  GetMaxHP()  const { return maxHp; }                //最大のHPを返す(整数型)。
	int  GetDamage() const { return damage; }
	
	float WORK = 0.0f;//労働。
	float HEAL = 0.0f;//休憩。


	enum enAnimationClip {
		enAnimationClip_Idle,
		enAnimationClip_Walk,
		enAnimationClip_Jump,
		enAnimationClip_Run,
		enAnimationClip_Num
	};

	AnimationClip animationClips[enAnimationClip_Num];   //アニメーションの総数が使えるもの。
	ModelRender m_modelRender;                           //モデルレンダー。
	Vector3 m_position = Vector3::Zero;                  //プレイヤーの座標。
	Vector3 moveSpeed  = Vector3::Zero;                  //プレイヤーの移動速度。
	CharacterController m_characterController;           //キャラコン。
	Quaternion m_rot;                                    //回転。
	FontRender m_dashStamina;
	Vector3 m_fontPos = Vector3(300.0f, 150.0f, 0.0f);   //フォントの座標。
	Rock* m_rock = nullptr;
	StaminaUI* m_staminaUI = nullptr;
	Game* m_game = nullptr;

	bool notDash = false;                                //ダッシュをさせるかさせない管理。
	bool jump = true;                                    //ジャンプのフラグ管理。
	bool isDash = false;
	//bool rc   = false;                                   //描画のフラグ管理。
private:
	int playerState    = 0;                              //プレイヤーのステート(状態)。
	int jumpCount      = 0;                              //ジャンプカウント。
	int maxjumpCount   = 2;                              //ジャンプカウント(Max2回まで)。
};

