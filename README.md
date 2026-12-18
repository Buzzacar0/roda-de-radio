# 📻 Roda de Rádio

**A roda de rádio do GTA V no GTA VI, agora com o seu Spotify como estação.**

Fork em português do **[Radio Wheel for GTA VI](https://github.com/qub3d2/gta6-radio-wheel)**, de qub3d2. Plugin do ViceHook para GTA VI (Xbox 1.0.2.1 no PC). Mantido pelo **Buzzacaro**.

[![Baixar](https://img.shields.io/github/v/release/Buzzacar0/roda-de-radio?label=baixar&style=for-the-badge)](../../releases/latest)

> Não inclui nenhum arquivo do jogo: as logos das rádios e a fonte do jogo são da Rockstar Games. A roda funciona sem elas (com nomes ou números) e você pode gerar as suas (veja abaixo).

## O que faz

- **Todas as rádios liberadas numa roda só**, mais "desligado". Rádios liberadas depois aparecem sozinhas.
- **Estação, música e artista** no meio, de qualquer rádio que você apontar.
- **Spotify como estação**: aponte para SPOTIFY e o app do Spotify no PC toca, com a capa do álbum redonda na roda e o nome da música. Sem login, sem chave e sem internet: usa os controles de mídia do Windows.
- Página **On Demand** dos podcasts, no carro e a pé (com fone), teclado e mouse ou controle.
- A câmera fica parada enquanto você escolhe, filtro de tela e câmera lenta opcional.
- Mais de 30 opções no `RodaDeRadio.ini` ou no jogo pelo [Menyoo DX12](https://github.com/joeplenty/menyoo-dx12).

## Teclas

| Ação | Teclado e mouse | Controle |
|---|---|---|
| Abrir a roda | segure **Z** | segure **LB** e depois **D-pad esquerda** |
| Escolher | mouse | analógico direito |
| Trocar | solte o Z | solte |
| Rádio / On Demand | rodinha do mouse | clique no analógico direito |
| Próxima música do Spotify | direcional para a direita | direcional para a direita |

No On Demand: Espaço/Y próximo episódio, Ctrl episódio anterior, Shift/X tocar ou pausar, botões do mouse/B e A voltam e avançam.

## Requisitos

- GTA VI no PC, build **Xbox 1.0.2.1**, rodando no [Vodka](https://github.com/skuza-oss/vodka)
- [ViceHook](https://github.com/0x000NULL/vicehook) (`ViceHook.dll` na pasta `mods`)
- Para o Spotify: o app do Spotify para Windows aberto
- Opcional: [Menyoo DX12](https://github.com/joeplenty/menyoo-dx12), para mudar as opções no jogo

Não precisa do Buzzacaro Menu.

## Instalação

1. Baixe o zip em [Releases](../../releases/latest).
2. Copie o conteúdo da pasta `mods` do zip para a pasta `mods` do jogo:

   ```
   mods\RodaDeRadio.asi
   mods\RodaDeRadio\                  badge_round.png, badge_square.png, off.png
   mods\menyooStuff\plugins\          RodaDeRadioMenu.dll (só se usar o Menyoo)
   ```

3. Abra o jogo (ou aperte **Insert**). Entre num carro e segure **Z**.

O `RodaDeRadio.ini` é criado na primeira vez. A roda lê as mudanças com o jogo aberto.

## Logos e fonte do jogo (cada um gera as suas)

As ferramentas em `tools\` precisam de Python com `pip install pillow numpy fonttools`:

- **Fonte:** com o jogo aberto, `python tools\extract_font.py mods\RodaDeRadio\font.ttf`
- **Logos das rádios:** tire prints da lista de rádios do jogo e rode `python tools\cut_logos.py mods\RodaDeRadio\logos print1.png=Circoloco,Cocoteo,DirtySouth,Emotion,Flash` (os nomes estão em `HASH` no script). Ou, se você extraiu os arquivos do seu próprio jogo, `tools\logos_do_jogo.py`.
- **Podcasts e preto e branco:** `tools\cut_podcasts.py` e `tools\grey_logos.py`.

## Controle

O combo LB + D-pad esquerda precisa de um ViceHook compilado com [este patch](patches/vicehook-block-game-pad.patch). Sem ele, todo o resto funciona.

## Compilar

Dê dois cliques em `build.bat` (Visual Studio 2022 ou Build Tools com C++; o CMake vem junto). Sai `build\RodaDeRadio.asi` e `build\RodaDeRadioMenu.dll`.

## Créditos

- **[Radio Wheel for GTA VI](https://github.com/qub3d2/gta6-radio-wheel)**, de qub3d2 (MIT): a roda inteira. Este repositório é um fork dele.
- Spotify: ideia do [gta6-spotify-radio](https://github.com/dazacode/gta6-spotify-radio), de dazacode (controlar o Spotify pelos controles de mídia do Windows); o código do Spotify aqui é próprio.
- [ViceHook](https://github.com/0x000NULL/vicehook), de Ethan Aldrich (MIT): o SDK em `SDK\` (`LICENSE-vicehook`); nomes dos natives do NativeDB do ScriptHook VI (CC BY 4.0, `LICENSE-nativedb`).

## Licença

MIT, a mesma do original. Veja `LICENSE`.
