#pragma once
class Game;
class Load;
class Title:public IGameObject
{
public:
	Title() {};
	~Title() {};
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

	float GetCurrentAlpha() const
	{
		return m_currentAlpha;
	}

	enum EnState {
		enState_FadeIn,
		enState_FadeOut
	};

	EnState m_state = enState_FadeIn;                //状態。
	float m_currentAlpha = 1.0f;                     //α値。変更すると透明になる。
	SpriteRender m_titleRender;                      //スプライトレンダー。
	FontRender m_AfontRender;                        //Aボタンのフォントレンダー。
	FontRender m_titleFontRender;                    //タイトルフォント。
	//Vector3 m_pos = Vector3(-400.0f, 400.0f, 0.0f);   //タイトルの座標。
	Vector3 m_position = Vector3::Zero;              //フォントレンダーの座標。

	SoundSource * m_titleBGM = nullptr;//タイトルBGM。
	SoundSource * m_clickSe = nullptr;
	Game        * game       = nullptr;
	Load        * m_load     = nullptr;
};

