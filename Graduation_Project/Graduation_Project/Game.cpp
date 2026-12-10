#include "Game.h"
#include "GameObject.h"
#include "Quaternion.h"
#include "Scene.h"

#include <memory>
#include <cassert>

#include "DxLib.h"

bool Game::Initialize()
{
    // Y軸90度の回転を設定
    Vector3 eulerAngles = {
        0.0f,
        1.5707963f,
        0.0f
    };

    // 従来の方法で回転行列を生成
    Matrix4x4 oldMatrix = Matrix4x4::CreateRotationY(eulerAngles.y);

    // Quaternionに変換
    Quaternion rotation = Quaternion::FromEuler(eulerAngles);

    // Quaternionから回転行列を生成
    Matrix4x4 quaternionMatrix = rotation.ToMatrix();

    // 同じ方向ベクトルを変換
    Vector3 oldResult =
        oldMatrix.TransformDirection({ 1.0f, 0.0f, 0.0f });

    Vector3 quaternionResult =
        quaternionMatrix.TransformDirection({ 1.0f, 0.0f, 0.0f });

    // 結果を表示
    printfDx(
        "Old: X=%f Y=%f Z=%f\n",
        oldResult.x,
        oldResult.y,
        oldResult.z
    );

    printfDx(
        "Quaternion: X=%f Y=%f Z=%f\n",
        quaternionResult.x,
        quaternionResult.y,
        quaternionResult.z
    );

    printfDx(
        "Quaternion: x=%f y=%f z=%f w=%f\n",
        rotation.x,
        rotation.y,
        rotation.z,
        rotation.w
    );

    return true;
}

void Game::Update(float deltaTime)
{
    // ゲーム内の更新処理をここに実装する
}

void Game::Render()
{
    // ゲーム画面の描画処理
    DrawString(20,20,"YEngine Start!",GetColor(255, 255, 255));
}

void Game::Finalize()
{
    // ゲーム固有の終了処理
}
