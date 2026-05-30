#pragma once
#pragma once
#define VALID( x ) ( x != NULL && HIWORD( x ) )
LPD3DXFONT tFont;
POINT cPos;
bool Janela[8][2];
ID3DXFont* espFont;
POINT ClickPosicao;
ID3DXLine* pLine = NULL;
LPD3DXFONT pFont;
LPD3DXFONT xFont;
ID3DXSprite* textSprite;
D3DVIEWPORT9 viewport;

D3DCOLOR black = D3DCOLOR_XRGB(0, 0, 0);
D3DCOLOR gray = D3DCOLOR_XRGB(175, 175, 175);
D3DCOLOR white = D3DCOLOR_XRGB(255, 255, 255);
D3DCOLOR red = D3DCOLOR_XRGB(255, 0, 0);
D3DCOLOR orange = D3DCOLOR_XRGB(255, 128, 0);
D3DCOLOR yellow = D3DCOLOR_XRGB(255, 242, 0);
D3DCOLOR green = D3DCOLOR_XRGB(0, 255, 0);
D3DCOLOR lime = D3DCOLOR_XRGB(128, 255, 0);
D3DCOLOR green_dark = D3DCOLOR_XRGB(0, 128, 0);
D3DCOLOR blue = D3DCOLOR_XRGB(0, 0, 255);
D3DCOLOR cyan = D3DCOLOR_XRGB(0, 128, 255);
D3DCOLOR purple = D3DCOLOR_XRGB(255, 0, 255);

#define AzulW8				D3DCOLOR_ARGB(255, 0, 87, 130)
#define CinzaFundoJanela	D3DCOLOR_ARGB(255, 230, 230, 230)
#define VermelhoSistemaOFF  D3DCOLOR_ARGB(255, 255, 60, 60)
#define VermelhoSistemaON	D3DCOLOR_ARGB(255, 255, 23, 23)
#define Cinza				D3DCOLOR_ARGB(255, 150, 150, 150)

#define Red		D3DCOLOR_ARGB(255, 255, 000, 000)
#define Green	D3DCOLOR_ARGB(255, 0, 255, 34)
#define Blue	D3DCOLOR_ARGB(255, 63, 50, 226)
#define White	D3DCOLOR_ARGB(255, 255, 255, 255)
#define Black	D3DCOLOR_ARGB(255, 000, 000, 000)
#define Yellow	D3DCOLOR_ARGB(255, 255, 255, 000)
#define Purple	D3DCOLOR_ARGB(255, 100, 000, 150)
#define Pink	D3DCOLOR_ARGB(255, 255, 020, 145)
#define Orange	D3DCOLOR_ARGB(255, 255, 165, 000)
#define Grey	D3DCOLOR_ARGB(255, 128, 128, 128)
#define TGrey	D3DCOLOR_ARGB(10, 128, 128, 128)
#define Cyan	D3DCOLOR_ARGB(255, 0, 142, 210)
#define TBlack  D3DCOLOR_ARGB(200, 0, 0, 0)
#define TBlack2  D3DCOLOR_ARGB(150, 0, 0, 0)
#define TBlue	D3DCOLOR_ARGB(200, 63, 50, 226)

#define Cor_bord      D3DCOLOR_ARGB(200, 29, 29, 29)

#define TBlackB			D3DCOLOR_ARGB(200, 13, 7, 0)
#define Seletor			D3DCOLOR_ARGB(255, 89, 87, 87)
#define RedVinho		D3DCOLOR_ARGB(255, 122, 0, 0)
#define TGrayBlack		D3DCOLOR_ARGB(255, 42, 42, 42)
#define TGrayEdited		D3DCOLOR_ARGB(150, 50, 50, 50)
#define Green2			D3DCOLOR_ARGB(255, 28, 57, 24)
#define D3DFVF_TEXTUREVERTEX (D3DFVF_XYZRHW|D3DFVF_DIFFUSE|D3DFVF_TEX1)

typedef HRESULT(WINAPI *tEndScene)(LPDIRECT3DDEVICE9 pDevice);
tEndScene oEndScene;

struct D3DTLVERTEX
{
	float fX;
	float fY;
	float fZ;
	float fRHW;
	D3DCOLOR Color;
	float fU;
	float fV;
};

struct TEXTUREVERTEX
{
	D3DXVECTOR3 vec;
	FLOAT rhw;
	DWORD color;
	FLOAT u, v;
};

enum Gr_Orientation
{
	horizontal,
	vertical
};

void PrintText(int x, int y, DWORD color, const char* fmt, ...)
{
	char draw[99] = "";
	va_list va_alist;
	va_start(va_alist, fmt);
	RECT Rectangle = { x, y, 1000 + x, 1000 + y };
	_vsnprintf_s(draw + strlen(draw), 512, 511, fmt, va_alist);
	va_end(va_alist);
	// menu->drawText(x,y, r,g,b,    draw);
	pFont->DrawText(NULL, draw, -1, &Rectangle, 0, color);
}

void DrawLine(LPDIRECT3DDEVICE9 pDevice, float startX, float startY, float endX, float endY, D3DCOLOR dwColour)
{
	D3DTLVERTEX Vertex[2] = {
		{ (float)startX, (float)startY, 0.0f, 22.0f, dwColour },
		{ (float)endX, (float)endY, 22.0f, 22.0f, dwColour },
	};

	const DWORD FVFTL = D3DFVF_XYZRHW | D3DFVF_DIFFUSE;
	IDirect3DBaseTexture9* pTexture = NULL;
	DWORD dwLighting = 0, dwZEnable = 0, dwZFunc = 0, dwFVF = 0, dwColorOp = 0, dwColorArg = 0;
	pDevice->GetTexture(0, &pTexture);
	pDevice->GetRenderState(D3DRS_LIGHTING, &dwLighting);
	pDevice->GetRenderState(D3DRS_ZENABLE, &dwZEnable);
	pDevice->GetRenderState(D3DRS_ZFUNC, &dwZFunc);
	pDevice->GetFVF(&dwFVF);
	pDevice->GetTextureStageState(0, D3DTSS_COLOROP, &dwColorOp);
	pDevice->GetTextureStageState(0, D3DTSS_COLORARG1, &dwColorArg);
	pDevice->SetTexture(0, NULL);
	pDevice->SetRenderState(D3DRS_LIGHTING, FALSE);
	pDevice->SetRenderState(D3DRS_ZENABLE, FALSE);
	pDevice->SetRenderState(D3DRS_ZFUNC, D3DCMP_ALWAYS);
	pDevice->SetFVF(FVFTL);
	pDevice->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
	pDevice->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_DIFFUSE);
	pDevice->DrawPrimitiveUP(D3DPT_LINESTRIP, 1, &Vertex, sizeof(D3DTLVERTEX));
	pDevice->SetTexture(0, pTexture);
	pDevice->SetRenderState(D3DRS_LIGHTING, dwLighting);
	pDevice->SetRenderState(D3DRS_ZENABLE, dwZEnable);
	pDevice->SetRenderState(D3DRS_ZFUNC, dwZFunc);
	pDevice->SetFVF(dwFVF);
	pDevice->SetTextureStageState(0, D3DTSS_COLOROP, dwColorOp);
	pDevice->SetTextureStageState(0, D3DTSS_COLORARG1, dwColorArg);
}

void FillRGB1(int x, int y, int w, int h, D3DCOLOR color, IDirect3DDevice9* gpDevice)

{

	D3DRECT rec = { x, y, x + w, y + h };

	gpDevice->Clear(1, &rec, D3DCLEAR_TARGET, color, 0, 0);

}
void DrawHealthBar1(LPDIRECT3DDEVICE9 gpDevice, int x, int y, float health, int w, int h, D3DCOLOR color)
{


	x -= w / 2;

	y -= h / 2;

	FillRGB1(x, y, w, h + 1, D3DCOLOR_ARGB(255, 000, 000, 000), gpDevice);

	UINT hw = (UINT)(((w - 2) * health) / 100);

	FillRGB1(x + 1, y + 1, hw, h - 1, color, gpDevice);

}

void FillRGB(INT x, INT y, INT w, INT h, D3DCOLOR color, LPDIRECT3DDEVICE9 pDevice)
{
	D3DRECT rec = { x, y, x + w, y + h };
	pDevice->Clear(1, &rec, D3DCLEAR_TARGET, color, 0, 0);
}


void drawText(int x, int y, D3DCOLOR dwColour, DWORD Flag, LPD3DXFONT Font, const char* text, ...)
{
	D3DCOLOR colour = dwColour;

	RECT rct;
	rct.left = x - 1;
	rct.right = x + 1;
	rct.top = y - 1;
	rct.bottom = y + 1;

	va_list va_alist;
	char logbuf[256] = { 0 };
	va_start(va_alist, text);
	_vsnprintf(logbuf + strlen(logbuf), sizeof(logbuf) - strlen(logbuf), text, va_alist);
	va_end(va_alist);

	tFont->DrawText(0, logbuf, -1, &rct, Flag | DT_NOCLIP, colour);
}
void DrawLiness(LPDIRECT3DDEVICE9 pDevice, float startX, float startY, float endX, float endY, D3DCOLOR dwColour)
{
	D3DTLVERTEX Vertex[2] = {
		{ (float)startX, (float)startY, 0.0f, 1.0f, dwColour },
		{ (float)endX, (float)endY, 1.0f, 1.0f, dwColour },
	};

	const DWORD FVFTL = D3DFVF_XYZRHW | D3DFVF_DIFFUSE;
	IDirect3DBaseTexture9* pTexture = NULL;

	DWORD dwLighting = 0, dwZEnable = 0, dwZFunc = 0, dwFVF = 0, dwColorOp = 0, dwColorArg = 0;

	pDevice->GetTexture(0, &pTexture);
	pDevice->GetRenderState(D3DRS_LIGHTING, &dwLighting);
	pDevice->GetRenderState(D3DRS_ZENABLE, &dwZEnable);
	pDevice->GetRenderState(D3DRS_ZFUNC, &dwZFunc);
	pDevice->GetFVF(&dwFVF);
	pDevice->GetTextureStageState(0, D3DTSS_COLOROP, &dwColorOp);
	pDevice->GetTextureStageState(0, D3DTSS_COLORARG1, &dwColorArg);

	pDevice->SetTexture(0, NULL);
	pDevice->SetRenderState(D3DRS_LIGHTING, FALSE);
	pDevice->SetRenderState(D3DRS_ZENABLE, FALSE);
	pDevice->SetRenderState(D3DRS_ZFUNC, D3DCMP_ALWAYS);
	pDevice->SetFVF(FVFTL);
	pDevice->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
	pDevice->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_DIFFUSE);

	pDevice->DrawPrimitiveUP(D3DPT_LINESTRIP, 1, &Vertex, sizeof(D3DTLVERTEX));

	pDevice->SetTexture(0, pTexture);
	pDevice->SetRenderState(D3DRS_LIGHTING, dwLighting);
	pDevice->SetRenderState(D3DRS_ZENABLE, dwZEnable);
	pDevice->SetRenderState(D3DRS_ZFUNC, dwZFunc);
	pDevice->SetFVF(dwFVF);
	pDevice->SetTextureStageState(0, D3DTSS_COLOROP, dwColorOp);
	pDevice->SetTextureStageState(0, D3DTSS_COLORARG1, dwColorArg);
}