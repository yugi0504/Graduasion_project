#include "Game.h"
#include "GameObject.h"
#include "Scene.h"

#include <memory>
#include <cassert>

#include "DxLib.h"

bool Game::Initialize()
{
    // 親オブジェクトを作成
    auto parent = std::make_unique<GameObject>("Parent");

    // 子オブジェクトを作成
    auto child = std::make_unique<GameObject>("Child");

    // 親のTransformを設定
    parent->GetTransform().SetPosition({ 10.0f, 0.0f, 0.0f });
    parent->GetTransform().SetRotation({ 0.0f, 1.5707963f, 0.0f });
    parent->GetTransform().SetScale({ 2.0f, 2.0f, 2.0f });

    // 子のTransformを設定
    child->GetTransform().SetPosition({ 5.0f, 0.0f, 0.0f });

    // 親子関係を構築
    parent->AddChild(std::move(child));

    // ワールド座標を取得
    Vector3 worldPosition = parent->GetChildren()[0]->GetWorldPosition();

    printfDx(
        "World Position: X=%f, Y=%f, Z=%f\n",
        worldPosition.x,
        worldPosition.y,
        worldPosition.z
    );

    // Y軸90度回転・2倍拡大の行列を作成
    Matrix4x4 matrix = Matrix4x4::CreateTransform(
        {},
        { 0.0f, 1.5707963f, 0.0f },
        { 2.0f, 2.0f, 2.0f }
    );

    // ローカルX方向をワールド方向へ変換
    Vector3 direction = matrix.TransformDirection({ 1.0f, 0.0f, 0.0f });

    printfDx(
        "Direction: X=%f, Y=%f, Z=%f\n",
        direction.x,
        direction.y,
        direction.z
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
