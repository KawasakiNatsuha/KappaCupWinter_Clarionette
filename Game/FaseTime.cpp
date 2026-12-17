#include "stdafx.h"
#include "FaseTime.h"
#include "Player.h"
#include "UI.h"
#include "Game.h"

FaseTime::FaseTime() :gen(std::random_device{}()), notemode(0, 4),item(0,99),itemPos(-99,99)
{
	//Playerを見る
	player = FindGO<Player>("player");

	game = FindGO<Game>("game");

	//UIを見る
	ui = FindGO<UI>("ui");
}

FaseTime::~FaseTime()
{

}

void FaseTime::Update()
{
	if (game->isInGame == false)
	{
		return;
	}

	if (player->isWait == true)
	{
		return;
	}

	if (ui->IsChange == false)
	{
		//時間経過
		deltaTime += gameTime.GetFrameDeltaTime();
		if (deltaTime >= 1.0f)
		{
			faseTimer -= 1;
			deltaTime -= 1.0f;

			if (faseTimer <= 3)
			{
				//ここで効果音再生
				game->IsPlaySound(9);
			}
		}
	}

	//敵のフェーズ時のみアイテムが発生している場合
	if (nowFase == evadeFase && isItem == true)
	{
		Vector3 dif = randPos - player->position;
		float dictance = dif.LengthSq();
		//アイテムの範囲内に入っていたら
		if (dictance < 100.0f * 100.0f)
		{
			//効果を発生させて
			player->Item(itemIndex);
			if (itemIndex >= 3)
			{
				//ui->PlayEffects(4, player->position, 0, itemIndex);			//memo::なんかうまくいかないからコメントアウト
			}
			//アイテムを削除する
			ui->DeleteItem();
			ui->GetItem(itemIndex);
			itemIndex = 0;
			isItem = false;
		}
	}

	//タイマー0でフェーズ切り替え
	//攻撃フェーズ→回避フェーズ
	if (nowFase == attackFase && faseTimer <= 0)
	{
		ui->PhaseIndex = 1;
		ui->ChangePhase();

		faseTimer = firstTime;
		//回避フェーズに切り替わるとき、攻撃モードでないなら初期状態(攻撃モード)に戻す
		if (player->playerMode != Player::PlayerMode::attack)
		{
			player->PlayerModeChange(Player::PlayerMode::installation);
		}

		//アイテムが発生しているなら
		if (isItem == true)
		{
			int itemRandom = item(gen) % 100;				//種類の抽選
			if (player->HP <= 50)							//HPが5割以下なら弾帳消しとジャンプ回数+の確率アップ
			{
				if (itemRandom <= 30)
				{
					itemIndex = 1;						//紫。敵の弾帳消し
				}
				else if (itemRandom <= 50)
				{
					itemIndex = 2;						//緑。回復
				}
				else if (itemRandom <= 60)
				{
					itemIndex = 3;						//赤。攻撃アップ
				}
				else if (itemRandom <= 70)
				{
					itemIndex = 4;						//青。弾のスピードアップとCT短縮
				}
				else
				{
					itemIndex = 5;						//オレンジ。二段ジャンプの回数+1 
				}
			}
			else if (player->HP <= 30)						//HPが3割以下なら更に回復の確率アップ
			{
				if (itemRandom <= 25)
				{
					itemIndex = 1;						//紫。敵の弾帳消し
				}
				else if (itemRandom <= 65)
				{
					itemIndex = 2;						//緑。回復
				}
				else if (itemRandom <= 70)
				{
					itemIndex = 3;						//赤。攻撃アップ
				}
				else if (itemRandom <= 75)
				{
					itemIndex = 4;						//青。弾のスピードアップとCT短縮
				}
				else
				{
					itemIndex = 5;						//オレンジ。二段ジャンプの回数+1 
				}
			}
			else											//元気なら等倍
			{
				if (itemRandom <= 20)
				{
					itemIndex = 1;						//紫。敵の弾帳消し
				}
				else if (itemRandom <= 40)
				{
					itemIndex = 2;						//緑。回復
				}
				else if (itemRandom <= 60)
				{
					itemIndex = 3;						//赤。攻撃アップ
				}
				else if (itemRandom <= 80)
				{
					itemIndex = 4;						//青。弾のスピードアップとCT短縮
				}
				else
				{
					itemIndex = 5;						//オレンジ。二段ジャンプの回数+1 
				}
			}

			ui->PlayEffects(3, randPos, 0, itemIndex);			//ここで本当のアイテム発生！
		}

		nowFase = evadeFase;

		//ここで効果音再生
		game->IsPlaySound(7);
	}
	//回避フェーズ→攻撃フェーズ
	else if (nowFase == evadeFase && faseTimer <= 0)
	{
		ui->PhaseIndex = 0;
		ui->ChangePhase();

		faseTimer = firstTime;
		//攻撃フェーズに戻るとき、ターン+1
		TurnCount += 1;
		nowFase = attackFase;

		//ここで効果音再生
		game->IsPlaySound(8);

		//アイテムが発生しているなら
		if (isItem == true)
		{
			//アイテムを消去して
			ui->DeleteItem();
			isItem = false;
		}

		//更にアイテムが発生するかどうかの抽選
		int itemRand = 30;						//初期値は30%
		itemRand += isBefereItem * 10;			//アイテム発生がないターン数×10%を加算
		if (player->HP <= 30)					//プレイヤーHPが三割以下のとき
		{
			itemRand += 10;						//更に10%加算
		}
		if (itemRand > 100)
		{
			itemRand = 100;
		}
		int random = item(gen) % 100;
		if (random < itemRand)					//アイテム発生！(今は灰色のハイライト表示)
		{
			do
			{
				randPos =
				{
					player->position.x + itemPos(gen) * 5,
					player->position.y + itemPos(gen) * 3,
					player->position.z + itemPos(gen) * 5
				};

			} while ((randPos - player->position).Length() < 100.0f);		//一定範囲内ならやりなおし
			ui->PlayEffects(3, randPos, 0, 0);								//灰色エフェクト表示
			ui->PlayItem();													//アイテム発生を通知
			isBefereItem = 0;												//経過ターンリセット
			isItem = true;
		}
		else
		{
			isBefereItem++;			//アイテム発生がなかったら経過ターン記録
			isItem = false;
		}

		while (true)
		{
			//ここで音符の抽選
			nowNoteIndex[0] = notemode(gen);
			nowNoteIndex[1] = notemode(gen);

			if (nowNoteIndex[0] != nowNoteIndex[1])
			{
				nowNoteIndex[2] = notemode(gen);

				//全部違う数値にできたらループ脱出
				if (nowNoteIndex[0] != nowNoteIndex[2] && nowNoteIndex[1] != nowNoteIndex[2])
				{
					break;
				}
			}
		}
	}
}

void FaseTime::Render(RenderContext& rc)
{
	timeFont.Draw(rc);
}

void FaseTime::Init()
{
	nowFase = evadeFase;
	TurnCount = 0;
	faseTimer = 0;
}