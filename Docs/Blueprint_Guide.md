# Stranger Things: Max Escape - UE5 开发指南

## 项目概述

**游戏类型**: 无限奔跑者 (Infinite Runner)
**目标平台**: Android & iOS
**引擎**: Unreal Engine 5.4+

## 核心角色

### Max Character (玩家角色)

1. **创建 Blueprint**: `BP_MaxCharacter`
   - 继承自 `AStrangerThingsRunCharacter`
   - 添加 Skeletal Mesh (Max 模型)
   - 添加 Physics Capsule Component

2. **动画 Blueprint**: `ABP_Max`
   - 状态机: Running | Jumping | Sliding | Dead | Victory
   - 使用 BlendSpace1D 实现平滑过渡

3. **输入映射**:
   - Swipe Left → MoveLeft
   - Swipe Right → MoveRight  
   - Swipe Up → Jump
   - Swipe Down → Slide

## 游戏系统

### 1. 赛道系统 (Lane System)

- 3条赛道，宽度 200 单位
- 赛道位置: X = -200, 0, 200
- 使用 Timeline 实现平滑换道

### 2. 障碍物系统

**障碍物类型**:
- 🌲 Tree (树木) - 需跳跃
- 🪨 Rock (岩石) - 需跳跃
- 🌿 Vine (藤蔓) - 需滑铲

**生成逻辑**:
```
Every 0.5-2.0 seconds:
  Random Lane (0-2)
  Random Obstacle Type
  Spawn at Y = -2000 (off screen)
  Move forward at GameSpeed
  Destroy at Y > 2000
```

### 3. 宝石系统

- 💎 Crystal (宝石) - 收集 +50 分
- 生成逻辑同障碍物
- 使用 Niagara Particle Effect

### 4. 敌人系统

**Demogorgon**:
- 在玩家后方追逐
- 距离过近 → Game Over
- 使用 AI 追踪

**Vecna**:
- 随机出现远程攻击
- 红色光球投射物

### 5. 胜利条件

- 跑过 2000 米到达山洞
- 播放胜利动画
- 显示家具布置

## 家具选择系统

### 可选家具

| ID | 名称 | 3D模型 | Emoji |
|----|------|--------|-------|
| 0 | Chair | 椅子 | 🪑 |
| 1 | Lamp | 台灯 | 💡 |
| 2 | Table | 桌子 | 🪵 |
| 3 | Radio | 收音机 | 📻 |

### UI 选择界面

1. **主菜单**: 开始游戏按钮
2. **选择界面**: 4个家具选项卡片
3. **游戏界面**: HUD 显示分数/宝石/距离
4. **结束界面**: 胜利/失败画面

## UI (UMG)

### 1. WBP_MainMenu
- 游戏标题 "MAX ESCAPE"
- "START GAME" 按钮
- 背景视频循环播放

### 2. WBP_FurnitureSelect
- 4个家具卡片 (Horizontal Box)
- 点击选择 → 存储到 GameMode
- "RUN!" 按钮开始游戏

### 3. WBP_GameHUD
- 分数 (左上)
- 宝石数量 (右上)
- 进度条 (底部)
- 敌人警示 (底部)

### 4. WBP_GameOver
- "CAUGHT!" 标题
- 最终分数
- "TRY AGAIN" 按钮

### 5. WBP_Victory
- "ESCAPED!" 标题
- Max 欣慰笑容动画
- 家具放入山洞动画
- "PLAY AGAIN" 按钮

## 音效系统

### 背景音乐 (BGM)

1. **主菜单**: "Running Up That Hill" - Kate Bush
2. **游戏中**: 紧张节奏音乐 (loop)
3. **胜利**: "Running Up That Hill" (完整版)

### 音效 (SFX)

| 事件 | 音效 |
|------|------|
| 跳跃 | whoosh.wav |
| 滑铲 | slide.wav |
| 收集宝石 | chime.wav |
| 碰撞障碍 | crash.wav |
| 敌人逼近 | heartbeat.wav |

### 音频实现

```
// 在 Character 中
UPROPERTY(EditAnywhere)
UAudioComponent* BGMComponent;

UPROPERTY(EditAnywhere)
USoundBase* JumpSound;

UFUNCTION()
void PlayJumpSound() { UGameplayStatics::PlaySound2D(this, JumpSound); }
```

## 敌人 AI

### Demogorgon

```cpp
// 追踪逻辑
void ADemogorgon::Tick(float DeltaTime)
{
    // 保持在玩家后方
    FVector TargetPos = Player->GetActorLocation() + FVector(0, 300, 0);
    FVector NewPos = FMath::VInterpTo(GetActorLocation(), TargetPos, DeltaTime, 1.0f);
    SetActorLocation(NewPos);
    
    // 距离 < 100 = 捕获
    if (DistanceToPlayer < 100)
    {
        GameMode->GameOver();
    }
}
```

### Vecna

```cpp
// 投射物攻击
void AVecna::Attack()
{
    // 每3秒发射红色光球
    FVector Direction = (Player->GetActorLocation() - GetActorLocation()).GetSafeNormal();
    SpawnProjectile(Direction);
}
```

## 胜利动画序列

1. **阶段 1**: Max 跑入山洞 (0-2秒)
2. **阶段 2**: 镜头拉远 (2-4秒)
3. **阶段 3**: 家具放置 (4-6秒)
4. **阶段 4**: Max 微笑 (6-8秒)
5. **阶段 5**: 显示分数 + 音乐高潮 (8-10秒)

## 打包设置

### Android

1. Project Settings → Platforms → Android
2. 启用 "Enable Google Play Services"
3. 配置 API Level 24+ (Android 7.0)
4. 打包: File → Package Project → Android → ETC2

### iOS

1. Project Settings → Platforms → iOS
2. 配置 Developer Team ID
3. 启用 "Remote Streaming"
4. 打包: File → Package Project → iOS

## 性能优化

1. **对象池**: 障碍物/宝石重复利用
2. **LOD**: 远距离模型简化
3. **Draw Call**: 合并静态网格
4. **内存**: 及时销毁不需要的对象

## 资源清单

### 3D 模型
- [ ] Max Character (Mixamo)
- [ ] Demogorgon
- [ ] Vecna
- [ ] Chair/Lamp/Table/Radio
- [ ] Trees/Rocks/Vines
- [ ] Cave Environment
- [ ] Upside Down Forest

### 音效
- [ ] Running Up That Hill (完整版)
- [ ] 跳跃/滑铲/收集音效

### 动画
- [ ] Max Run Cycle
- [ ] Max Jump
- [ ] Max Slide
- [ ] Max Death
- [ ] Max Victory
- [ ] Demogorgon Walk
- [ ] Vecna Float
