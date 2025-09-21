#pragma once
class RockManager;
class Game;
class Player;
class HPUI;
class Stage01;

class Rock:public IGameObject
{
public:
	Rock();
	~Rock();
	bool Start()override;
	void Update();
	void Move();
	void Render(RenderContext& rc);
	//void Init(const Vector3& startPosition);

	std::vector<Vector3>m_rocksSpawnPositions;
	std::vector<Rock*>  m_rocks;

	ModelRender m_rockRender;
	Vector3 m_scale = Vector3(1.5f, 1.5f, 1.5f);         //大きさ。
	Vector3 m_position;                                  //岩の座標。
	Vector3 m_moveSpeed = Vector3::Zero;                 //岩の移動速度(落下速度)。
	FontRender m_rockFontRender;

	Game         * m_game         = nullptr;
	Player       * m_player       = nullptr;
	HPUI         * m_hp           = nullptr;
	//Stage01      * m_stage       = nullptr;
	RockManager  * m_rockManager  = nullptr;
	SoundSource  * m_rockSe       = nullptr;
	SoundSource  * m_StageBreakSe = nullptr;
	SoundSource  * m_DamageSe     = nullptr;

private:
	std::array<Stage01*, 9> m_stages;
};

