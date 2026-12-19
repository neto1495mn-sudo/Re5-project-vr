<div align="center">

# RESIDENT EVIL 5 — PROJECT VR

**Resident Evil 5 in virtual reality, with your own hands.**

![Status](https://img.shields.io/badge/status-work%20in%20progress-orange)
![Platform](https://img.shields.io/badge/platform-Windows%20PCVR-blue)
![OpenXR](https://img.shields.io/badge/OpenXR-supported-brightgreen)
![Tested](https://img.shields.io/badge/tested%20with-Meta%20Quest%202-lightgrey)

<img src="assets/progress.svg" alt="Development progress: Game in VR 92%, Quest Move mode 70%" width="820">

**[🇺🇸 English](#-english)** · **[🇧🇷 Português](#-português)**

</div>

---

## 🇺🇸 English

**RE5 Project VR** turns the PC version of Resident Evil 5 into a first‑person virtual reality game. You see through your character's eyes, aim with your controller, draw weapons from holsters on your body, reload with your own hands, throw grenades with your arm and fight with your own movement in the punch interactions.

It is still RE5: the story, levels, enemies, damage and partner AI are the original ones. What changes is **how you act inside it**.

> 🚧 **Work in progress.** Some parts are still being tuned. The installer has not been released yet.

### 🚧 What is still missing

- Releasing the **installer**.
- **Sniper scopes**: zoom through the lens.
- **Bolt guide circle** on the remaining weapons.
- **Camera** that sometimes ends up facing the wrong way on certain game camera changes.
- **Quest Move mode**: final tuning and more testing.
- Testing with **headsets other than the Quest 2**.

### ✨ What it does

| | |
|---|---|
| 👀 **First person in stereo 3D** | The camera sits in the character's eyes, with a separate image per eye. Look around by moving your head. |
| 🙌 **Real hands** | The character's arms and fingers follow your controllers. Fingers close as you squeeze grip and trigger. |
| 🔫 **Holsters on your body** | Pistol at the hip, long gun on the back, knife on the shoulder, grenades and healing on the chest. |
| 🔁 **Manual reloading** | Drop the magazine, grab a new one from your belt, seat it and work the bolt. Shotguns take one shell at a time. |
| 🥊 **Punch interactions** | The game asks for a punch? Throw it with your own arm: your movement lands the blow. |
| 🤝 **Arm‑shaking QTE** | Grabbed by an enemy? Shake your controllers to break free. |
| 💣 **Physical throwing** | Grenades and eggs leave your hand at your hand's own speed, with real gravity and weight. |
| 🧍 **A body that follows you** | Lean your head and the torso bends. Step in your room and the character walks. |
| 🛡️ **Comfort first** | Cutscenes, menus and moments where the game takes the camera off the body go to a comfortable flat screen. |

### 🎮 Controls

Described for **Meta Quest Touch** controllers. The gun hand is the **right** one for Chris and the **left** one for Sheva, who is left‑handed: the mod mirrors everything on its own.

| Control | Action |
|---|---|
| **Left stick** | Move |
| **Right stick** | Turn |
| **Gun hand grip** | Hold the weapon. Let go and it returns to its holster |
| **Gun hand trigger** | Fire |
| **Other hand grip** | Support hand: two‑hand the gun, take the magazine, work the bolt |
| **A / B / X / Y** | The original game's buttons (action, dodge, inventory…) |
| **Y** | Opens the game's inventory |
| **B + Y together** | Opens and closes the **mod menu** |
| **Menu button** | Pause (Start) |
| **Left grip + menu button** | Skip cutscene (Back) |
| **Head** | Look around |
| **Real steps** | The character walks the same distance |
| **Shake the controllers** | Break free from a grab |
| **Punch motion** | Answer a melee prompt, such as a stunned Majini |

> The game's buttons keep working as always. The mod only adds gestures on top.

### 🔫 Weapons, holsters and reloading

#### Holsters on your body

Everything lives at a place on your body. **Reach there and squeeze the grip.**

| Place | What it holds |
|---|---|
| **Waist (gun hand hip)** | Pistols and magnums |
| **Back (over the shoulder)** | Long guns: SMGs, rifles, shotguns |
| **Opposite shoulder** | Knife |
| **Right chest** | Grenades |
| **Left chest** | Healing: spray, herbs and eggs |

- A weapon **only comes** when your hand grabs its holster. Release the grip and it goes back. Release while your hand is moving and it flies a little, then returns.
- Holsters follow the game's inventory. In the inventory, **X** sends the weapon under the cursor to its holster and **B** closes it.
- You can never draw herbs, ammo or any other item as if it were a weapon.
- Holsters are mirrored per character. With Sheva the knife sits on the right shoulder.

#### Holding and aiming

- **One hand:** the gun follows your wrist. The game's aim and the laser come out of the barrel.
- **Two hands:** bring the other hand to the right spot on the weapon and squeeze. The gun steadies, the torso turns about 45° toward the support side and the front hand steers the aim, like modern VR games.
- **Long gun in the front hand only:** you can let go with the rear hand and hold the rifle by its fore end alone, leaving the other hand free.
- **Weight and recoil:** every weapon has weight. A heavy one lags slightly when you start or stop moving. Each shot kicks the gun back and the muzzle up, and a spring brings it back. Two hands make it feel lighter.
- **Rumble:** each shot rumbles the controller. The minigun shakes hard, in time with its spinning barrels.
- **Holographic sight:** the MP5 has glass and a red dot, with adjustable size and brightness.
- **Laser:** always comes out of the weapon in your hand.

#### Reloading by hand

1. **Reach to your belt with the support hand** and squeeze the grip. The magazine drops out and a fresh one appears in your hand.
2. **Bring it to the weapon.** It seats using the game's original animation.
3. **Work the bolt** with the support hand.

| Weapon | How it reloads |
|---|---|
| Pistols, SIG 556, AK‑74, MP5, SMGs | Magazine and bolt, following the game's original motions |
| Shotguns | One shell at a time until full |
| Hydra | The gun breaks open to be loaded |
| **S75 sniper** | **Manual bolt after every shot** (see below) |
| Other weapons | The game's own reload, on the **A** button |

The new magazine holds **real ammo**: what you carry, up to the weapon's capacity. Give up halfway and the old magazine goes back as it was.

#### 🎯 S75 sniper: manual bolt

After **every shot** the trigger stays locked until you work the bolt by hand, like a real bolt‑action rifle:

1. **Grab the bolt knob** with the grip.
2. **Lift the lever** to unlock.
3. **Pull all the way back.**
4. **Push forward.**
5. **Lower the lever** to lock. The trigger returns.

It works with **either hand**: the support hand, or the rear hand when you hold the rifle by the front alone. There is no cheating: the bolt has to travel all the way back and forth.

### 🥊 Melee and QTEs

- **Punch interaction.** Shoot a Majini in the head and it staggers, and the game offers its melee prompt. Answer with a real punch: swing either arm and the blow lands the moment your fist moves, with the game's own damage and animation. The character's animation is sped up so the hit never waits, and the X button still works.
- **Fist icon.** In place of X, the prompt shows an animated fist, only on punch prompts.
- **Knife in hand.** Draw the knife from the shoulder and **actually slash**: the cut is the game's own, applied the moment the blade passes.
- **Punch the rock (chapter 6‑3).** In the scene where you must break the boulder, a real punch counts as the QTE. Your hand collides with the rock, the controller rumbles on contact, and the other hand follows the game's animation.
- **Breaking free of a grab.** When an enemy holds you, the game asks you to shake the stick. **Shake both controllers** up and down. Each shake counts as one stick flip on the game's own counter, so difficulty and failure are the RE5 ones. An animation of the controllers shaking replaces the stick icon.
- **Sheva's kick.** When Sheva frees you, you can watch the character fly in third person, if you prefer (menu option).

### 💣 Items, grenades, herbs and eggs

#### 🧰 Picking up items by hand

Walk up to an item on the floor and it **rises and floats** at chest height. Reach out and **squeeze the grip**: the item shrinks and settles in your palm. Let go and the game puts it in your **inventory**, with all its rules (full inventory, co‑op, sounds). Not taken? It gently settles back down.

The X button still picks items up, as always.

#### 💣 Grenades

1. **Take the grenade from your right chest.**
2. **Pull the pin with the other hand**: the pin swings under gravity, your finger hooks the ring and you pull.
3. **Throw.** Release the grip in motion: the grenade leaves at **your hand's speed**, with real gravity and the air drag of a 0.4 kg grenade.

Bounce, roll, fuse and explosion are the game's. You can only throw after the pin is out. Normal, fire and flash grenades are supported.

#### 🌿 Healing and eggs

- **Spray and herbs** live on the left chest. **Grip** to take, **trigger** to use. The game heals in its own way, and Sheva is healed too if she is close.
- **Eggs** behave like lighter grenades: throw them, or **bring them to your mouth** to eat.

### 🧍 Body, camera and movement

- **Adjustable eye height and eye advance**, in VR and on the flat screen.
- **Leaning body.** Tilt your head forward, back or sideways and the character's torso bends at the waist, taking the camera and hands along. Handy for looking under a ledge. The limit is adjustable.
- **Real walking.** Step in your room and the character walks the same distance. The stick still works.
- **Smooth turning**, with a dead zone so the body never turns on its own.
- **Dedicated aiming walk**, so you can move with the weapon raised. Speed is adjustable.
- **Arms and hands** follow the controllers, with elbows and shoulders in the right place. Arms never stretch: only the shoulder advances.
- **No hand in your face.** The camera stops drawing what is right against the eye, so hand and weapon never block your view.

### 🎬 Cutscenes, menus and vehicles

- **Menus always in 2D**, including the pause screen. In game, use the mod menu (B + Y).
- **Cutscenes and camera cuts on a flat screen.** When the game takes the camera off the body (cutscenes, certain interactions, the Mercenaries result screen), the image moves to a comfortable flat screen and returns to 3D right after. Being grabbed and aiming stay in 3D.
- **Boat:** the fixed guns (the boat's minigun and the other one) work with both grips and the left stick, with no flat screen, and a red dot on the target replaces the crosshair.
- **Jeep:** the ride is on the flat screen, to avoid motion sickness.
- **Skip cutscene:** left grip + menu button.

### 🕹️ Quest Move mode

Prefer to play seated, in third person? **Quest Move mode** is a flat screen like RE5 with PlayStation Move or RE4 on the Wii.

- Hold the **grip** to ready the weapon. A **small reticle** shows where the controller points.
- The **trigger** fires. The camera turns only with the stick.
- Option to use the **game's own mouse aim**.
- Quest Move is separate from immersive mode: turning one on does not touch the other.

### ⚙️ Mod menu

**B + Y together** open and close the menu, which has four tabs:

| Tab | What it adjusts |
|---|---|
| **Camera** | Eye height and advance, body lean, flat screen in scenes, Sheva's kick |
| **Quest Move** | Turns Quest Move mode and the game's mouse aim on |
| **Weapons** | Manual reload, weight and recoil, grenade, holographic sight |
| **Resolution** | Per‑eye resolution |

### 📋 Requirements

- **An original copy of Resident Evil 5 for PC (Steam)**, DirectX 9 version. The game is **not** included.
- **A PCVR headset with OpenXR.** Tested with **Meta Quest 2**. The mod recognizes Quest, Valve Index, HTC Vive, Windows Mixed Reality and Pico profiles, but only the Quest 2 has been tested.
- A graphics card with **Vulkan** support.

### 📦 Installation

The installer **has not been released yet**. When it is, it will be on this repository's **Releases** page.

**Download it only from here.** It installs what is needed, keeps a copy of anything it replaces, and comes with an uninstaller that undoes only what was installed, without touching the original game or your save.

### ⚠️ Notice

Fan project, not affiliated with or endorsed by Capcom. Resident Evil is a Capcom trademark. Use at your own risk and **back up your save**.

---

## 🇧🇷 Português

**RE5 Project VR** transforma o Resident Evil 5 de PC em um jogo de realidade virtual em primeira pessoa. Você vê pelos olhos do personagem, mira com o controle, saca a arma do coldre, recarrega com as próprias mãos, joga granada com o braço e luta com o próprio movimento nas interações de soco.

O jogo continua sendo o RE5: a história, as fases, os inimigos, o dano e o parceiro são os do original. O que muda é **como você age dentro dele**.

> 🚧 **Projeto em desenvolvimento.** Algumas partes ainda estão sendo ajustadas. O instalador ainda não foi lançado.

### 🚧 O que ainda falta

- Lançar o **instalador**.
- **Luneta das snipers**: zoom pela lente.
- **Círculo-guia do ferrolho** nas demais armas.
- **Câmera** que às vezes fica virada para o lado errado em certas trocas de câmera do jogo.
- **Modo Quest Move**: ajustes finais e mais testes.
- Testes com **outros headsets** além do Quest 2.

### Sumário

- [O que ainda falta](#-o-que-ainda-falta)
- [O que o jogo faz](#-o-que-o-jogo-faz)
- [Controles](#-controles)
- [Armas, coldres e recarga](#-armas-coldres-e-recarga)
- [Combate corpo a corpo e QTEs](#-combate-corpo-a-corpo-e-qtes)
- [Itens, granadas, ervas e ovos](#-itens-granadas-ervas-e-ovos)
- [Corpo, câmera e movimento](#-corpo-câmera-e-movimento)
- [Cenas, menus e veículos](#-cenas-menus-e-veículos)
- [Modo Quest Move](#-modo-quest-move)
- [Menu do mod](#-menu-do-mod)
- [Requisitos](#-requisitos)
- [Instalação](#-instalação)
- [Aviso](#-aviso)

---

### ✨ O que o jogo faz

| | |
|---|---|
| 👀 **Primeira pessoa em 3D** | A câmera fica nos olhos do personagem, com imagem estéreo para cada olho. Você olha em volta mexendo a cabeça. |
| 🙌 **Mãos de verdade** | Os braços e os dedos do personagem acompanham os seus controles. Os dedos se fecham conforme você aperta o grip e o gatilho. |
| 🔫 **Coldres no corpo** | Pistola na cintura, arma longa nas costas, faca no ombro, granadas e cura no peito. Você pega cada coisa no lugar certo. |
| 🔁 **Recarga manual** | Tire o pente, pegue outro no cinto, encaixe e puxe o ferrolho. Espingardas recebem um cartucho de cada vez. |
| 🥊 **Interação de soco** | O jogo pede um soco? Dê com o seu braço: o seu movimento aplica o golpe. |
| 🤝 **QTE com os braços** | Agarrado por um inimigo? Balance os controles para se soltar. |
| 💣 **Arremesso físico** | Granadas e ovos saem com a velocidade da sua mão, com gravidade e peso reais. |
| 🧍 **Corpo que acompanha você** | Incline a cabeça e o tronco dobra. Dê um passo no quarto e o personagem anda. |
| 🛡️ **Pensado contra enjoo** | Cenas, menus e momentos em que o jogo tira a câmera do corpo vão para uma tela plana confortável. |

---

### 🎮 Controles

Descrito para os controles **Meta Quest Touch**. A mão da arma é a **direita** com o Chris e a **esquerda** com a Sheva, que é canhota: o jogo espelha tudo sozinho.

| Controle | Ação |
|---|---|
| **Analógico esquerdo** | Andar |
| **Analógico direito** | Girar o personagem |
| **Grip da mão da arma** | Segurar a arma. Solte e ela volta ao coldre |
| **Gatilho da mão da arma** | Atirar |
| **Grip da outra mão** | Mão de apoio: segurar a arma com as duas mãos, pegar o pente, puxar o ferrolho |
| **A / B / X / Y** | Os botões do controle original do jogo (ação, esquiva, inventário…) |
| **Y** | Abre o inventário do jogo |
| **B + Y juntos** | Abre e fecha o **menu do mod** |
| **Botão de menu** | Pausa (Start) |
| **Grip esquerdo + botão de menu** | Pular a cena (Back) |
| **Cabeça** | Olhar em volta |
| **Passos de verdade** | O personagem anda a mesma distância |
| **Balançar os controles** | Soltar-se de um agarrão |
| **Movimento de soco** | Responder a um aviso de golpe, como num Majini atordoado |

> Os botões do jogo continuam funcionando como sempre. O mod só acrescenta gestos por cima.

---

### 🔫 Armas, coldres e recarga

#### Coldres no corpo

Cada coisa fica em um lugar do seu corpo. **Leve a mão até lá e aperte o grip.**

| Lugar | O que fica |
|---|---|
| **Cintura (quadril da mão da arma)** | Pistolas e magnums |
| **Costas (sobre o ombro)** | Armas longas: metralhadoras, fuzis, espingardas |
| **Ombro oposto** | Faca |
| **Peito direito** | Granadas |
| **Peito esquerdo** | Cura: spray, ervas e ovos |

- A arma **só vem** quando a sua mão pega no coldre dela. Soltou o grip? Ela volta ao coldre. Se você soltar com a mão em movimento, ela voa um pouco e retorna.
- Os coldres seguem o inventário do jogo. No inventário, **X** manda a arma sob o cursor para o coldre dela e **B** fecha.
- Ninguém saca erva, munição ou outro item como se fosse arma.
- Cada personagem tem os coldres espelhados para o seu lado. Com a Sheva, a faca fica no ombro direito.

#### Segurar e mirar

- **Uma mão:** a arma acompanha o seu pulso. A mira do jogo e o laser saem do cano.
- **Duas mãos:** leve a outra mão ao ponto certo da arma e aperte o grip. A arma fica mais firme, o tronco gira cerca de 45° para o lado de apoio e a mira passa a ser comandada pela mão da frente, como nos jogos de VR modernos.
- **Arma longa só na mão da frente:** você pode soltar a mão de trás e segurar o fuzil só pela parte da frente, deixando a outra mão livre.
- **Peso e coice:** cada arma tem peso. A pesada atrasa um pouco quando você começa ou para o movimento. O tiro empurra a arma para trás e o cano para cima, com uma mola que a traz de volta. Com as duas mãos a arma pesa menos.
- **Vibração:** cada tiro vibra o controle. A minigun treme forte, no ritmo dos canos girando.
- **Mira holográfica:** a MP5 tem vidro e ponto vermelho, com tamanho e brilho ajustáveis.
- **Laser:** sai sempre da arma que está na sua mão.

#### Recarga com as mãos

1. **Leve a mão de apoio até o cinto** e aperte o grip. O pente da arma cai e um pente novo aparece na sua mão.
2. **Leve o pente até a arma.** Ele encaixa pela animação original do jogo.
3. **Puxe o ferrolho** com a mão de apoio.

| Arma | Como recarrega |
|---|---|
| Pistolas, SIG 556, AK-74, MP5, submetralhadoras | Pente e ferrolho pelos movimentos originais do jogo |
| Espingardas | Um cartucho de cada vez, até encher |
| Hydra | A arma se abre para carregar |
| **Sniper S75** | **Ferrolho manual a cada tiro** (veja abaixo) |
| Outras armas | A recarga do jogo, pelo botão **A** |

O pente novo entra com **munição de verdade**: o que você carrega, até a capacidade da arma. Se largar a recarga no meio, o pente velho volta como estava.

#### 🎯 Sniper S75: ferrolho manual

Depois de **cada tiro**, o gatilho trava até você operar o ferrolho com a mão, como num rifle de ferrolho de verdade:

1. **Pegue o botão do ferrolho** com o grip.
2. **Levante a alavanca** para destravar.
3. **Puxe para trás** até o fim.
4. **Empurre para frente.**
5. **Abaixe a alavanca** para travar. O gatilho volta.

Funciona com **qualquer uma das duas mãos**: com a mão de apoio, ou com a mão de trás quando você segura o rifle só pela frente. Não dá para "enganar": o ferrolho precisa ir até o fim e voltar.

---

### 🥊 Combate corpo a corpo e QTEs

- **Interação de soco.** Acertou a cabeça de um Majini e ele cambaleou? O jogo mostra o aviso de golpe. Responda com um soco de verdade: mova qualquer um dos braços e o golpe sai assim que o punho se move, com o dano e a animação do próprio jogo. A animação do personagem é acelerada para o golpe não demorar, e o botão X continua funcionando.
- **Ícone do punho.** No lugar do X, o aviso mostra um punho animado, só nos golpes de soco.
- **Faca na mão.** Tire a faca do ombro e **corte de verdade**: o corte é o do jogo, no momento em que a lâmina passa.
- **Soco na pedra (capítulo 6-3).** Na cena em que é preciso quebrar a pedra, o soco real vale como o QTE. A mão tem colisão com a pedra, o controle vibra no toque, e a outra mão segura na animação do jogo.
- **Desvencilhar de um agarrão.** Quando um inimigo te prende, o jogo pede para chacoalhar o analógico. **Balance os dois controles** para cima e para baixo. Cada balanço conta como uma virada do analógico no contador original do jogo, então a dificuldade e a falha são as do RE5. A animação dos controles balançando aparece no lugar do desenho do analógico.
- **Chute da Sheva.** Quando a Sheva te livra do agarrão, você vê o personagem voando em terceira pessoa, se preferir (opção no menu).

---

### 💣 Itens, granadas, ervas e ovos

#### 🧰 Pegar itens com a mão

Chegou perto de um item no chão? Ele **sobe e flutua** na altura do peito. Pegue com a mão e **aperte o grip**: o item encolhe e se encaixa na palma. Solte e o jogo o coloca no **inventário**, com todas as regras dele (cheio, coop, sons). Não pegou? Ele volta ao chão com suavidade.

O botão X continua pegando itens, como sempre.

#### 💣 Granada

1. **Pegue a granada no peito direito.**
2. **Tire o pino com a outra mão**: o pino balança sob a gravidade, o dedo se encaixa no anel e você puxa.
3. **Jogue.** Solte o grip em movimento: a granada sai com a **velocidade da sua mão**, com gravidade real e a resistência do ar de uma granada de 0,4 kg.

Quique, rolagem, tempo e explosão são os do jogo. Só dá para jogar depois de tirar o pino. Granadas normais, de fogo e de luz.

#### 🌿 Cura e ovos

- **Spray e ervas** ficam no peito esquerdo. **Grip** para pegar, **gatilho** para usar. O jogo cura do jeito dele, e a Sheva é curada junto se estiver perto.
- **Ovos** funcionam como granadas mais leves: jogue-os, ou **leve à boca** para comer.

---

### 🧍 Corpo, câmera e movimento

- **Altura e avanço dos olhos** ajustáveis, em VR e na tela plana.
- **Corpo que se inclina.** Incline a cabeça para frente, para trás ou para o lado, e o tronco do personagem dobra na cintura, levando câmera e mãos junto. Bom para olhar embaixo de um lugar alto. O limite é ajustável.
- **Andar de verdade.** Dê passos no quarto e o personagem anda a mesma distância. O analógico continua funcionando.
- **Giro suave**, com zona morta para o corpo não girar sozinho.
- **Caminhada ao mirar** própria, para você se mover com a arma levantada. A velocidade é ajustável.
- **Mãos e braços** dos personagens seguem os controles, com o cotovelo e o ombro no lugar certo. Os braços não esticam: só o ombro avança.
- **Sem a mão no rosto.** A câmera deixa de desenhar o que está colado no olho, para a mão e a arma não atrapalharem.

---

### 🎬 Cenas, menus e veículos

- **Menus sempre em 2D**, inclusive a pausa. Dentro do jogo você mexe com o menu do mod (B + Y).
- **Cenas e cortes de câmera em tela plana.** Quando o jogo tira a câmera do corpo (cutscenes, certas interações, a tela de resultado do Mercenários), a imagem vai para uma tela plana e confortável, e volta ao 3D logo depois. Ser agarrado e mirar continuam em 3D.
- **Barco:** as armas fixas (a minigun do barco e a outra) funcionam com os dois grips e o analógico esquerdo, sem tela plana, com um ponto vermelho no alvo no lugar da cruz.
- **Jipe:** a viagem é em tela plana, para evitar enjoo.
- **Pular cena:** grip esquerdo + botão de menu.

---

### 🕹️ Modo Quest Move

Prefere jogar sentado, em terceira pessoa? O **Modo Quest Move** é uma tela plana como o RE5 com PlayStation Move ou o RE4 do Wii.

- Segure o **grip** para preparar a arma. Aparece uma **mirinha** onde o controle aponta.
- O **gatilho** atira. A câmera só gira pelo analógico.
- Opção para usar a **mira do mouse do próprio jogo**.
- O Quest Move é separado do modo imersivo: ligar um não mexe no outro.

---

### ⚙️ Menu do mod

**B + Y juntos** abrem e fecham o menu, que tem quatro abas:

| Aba | O que ajusta |
|---|---|
| **Câmera** | Altura e avanço dos olhos, inclinação do corpo, tela plana nas cenas, chute da Sheva |
| **Quest Move** | Liga o modo Quest Move e a mira do mouse do jogo |
| **Armas** | Recarga manual, peso e coice, granada, mira holográfica |
| **Resolução** | Resolução por olho |

---

### 📋 Requisitos

- **Resident Evil 5 original para PC (Steam)**, versão DirectX 9. O jogo **não** vem junto.
- **Headset de PCVR com OpenXR.** Testado com **Meta Quest 2**. O mod reconhece perfis do Quest, Valve Index, HTC Vive, Windows Mixed Reality e Pico, mas só o Quest 2 foi testado.
- Placa de vídeo com suporte a **Vulkan**.

### 📦 Instalação

O instalador **ainda não foi lançado**. Quando sair, estará na página **Releases** deste repositório.

**Baixe somente daqui.** Ele instala o necessário, guarda uma cópia do que trocar e tem um desinstalador que desfaz só o que foi instalado, sem tocar no jogo original nem no seu save.

### ⚠️ Aviso

Projeto de fã, sem ligação com a Capcom. Resident Evil é marca da Capcom. Use por sua conta e risco e **guarde uma cópia do seu save**.

---

<div align="center">

**RE5 Project VR** · by **Neto1495**

[License](LICENSE) · [Third-party notices](THIRD-PARTY-NOTICES.md)

</div>
