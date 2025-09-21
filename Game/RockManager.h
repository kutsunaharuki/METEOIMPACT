#pragma once
class Stage01;
class Rock;
class Player;
class RockManager:public IGameObject
{
public:
	RockManager();
	~RockManager();
	bool Start();
	void Update();
	void InitRockPool(int poolSize);
	Rock* GetInactiveRock();
	std::vector<Rock*> m_rockPool;//岩プール。
	
	Player* m_player = nullptr;//プレイヤーへの参照。
	Stage01* m_stage = nullptr;//ステージへの参照。

	//岩の出現間隔。
	float m_spwanTimer = 0.0f;//敵出現のタイマー。
	int m_rockCount = 0;//現在の敵の数。
};

