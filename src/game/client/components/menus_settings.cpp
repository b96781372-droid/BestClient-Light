/* (c) Magnus Auvinen. See licence.txt in the root of the distribution for more information. */
/* If you are missing that file, acquire a complete release at teeworlds.com.                */
#include "menus.h"

#include <base/dbg.h>
#include <base/math.h>
#include <base/str.h>

#include <engine/graphics.h>
#include <engine/shared/config.h>

#include <game/client/components/menu_background.h>
#include <game/client/gameclient.h>
#include <game/client/ui.h>
#include <game/localization.h>

void CMenus::SetNeedSendInfo()
{
	if(m_Dummy)
		m_NeedSendDummyinfo = true;
	else
		m_NeedSendinfo = true;
}

void CMenus::RenderSettings(CUIRect MainView)
{
	// render background
	CUIRect Button, TabBar, RestartBar;
	MainView.VSplitRight(120.0f, &MainView, &TabBar);
	MainView.Draw(ms_ColorTabbarActive, IGraphics::CORNER_B, 10.0f);
	MainView.Margin(20.0f, &MainView);

	const bool NeedRestart = m_NeedRestartGraphics || m_NeedRestartSound || m_NeedRestartUpdate;
	if(NeedRestart)
	{
		MainView.HSplitBottom(20.0f, &MainView, &RestartBar);
		MainView.HSplitBottom(10.0f, &MainView, nullptr);
	}

	TabBar.HSplitTop(50.0f, &Button, &TabBar);
	Button.Draw(ms_ColorTabbarActive, IGraphics::CORNER_BR, 10.0f);

	const char *apTabs[SETTINGS_LENGTH] = {
		Localize("Language"),
		Localize("General"),
		Localize("Player"),
		Client()->IsSixup() ? "Tee 0.7" : Localize("Tee"),
		Localize("Appearance"),
		Localize("Controls"),
		Localize("Graphics"),
		Localize("Sound"),
		Localize("DDNet"),
		Localize("Assets"),
		Localize("WANTED"),
		Localize("Credits")};
	static CButtonContainer s_aTabButtons[SETTINGS_LENGTH];

	for(int i = 0; i < SETTINGS_LENGTH; i++)
	{
		TabBar.HSplitTop(10.0f, nullptr, &TabBar);
		TabBar.HSplitTop(26.0f, &Button, &TabBar);
		if(DoButton_MenuTab(&s_aTabButtons[i], apTabs[i], g_Config.m_UiSettingsPage == i, &Button, IGraphics::CORNER_R, &m_aAnimatorsSettingsTab[i]))
			g_Config.m_UiSettingsPage = i;
	}

	if(g_Config.m_UiSettingsPage == SETTINGS_LANGUAGE)
	{
		GameClient()->m_MenuBackground.ChangePosition(CMenuBackground::POS_SETTINGS_LANGUAGE);
		RenderLanguageSettings(MainView);
	}
	else if(g_Config.m_UiSettingsPage == SETTINGS_GENERAL)
	{
		GameClient()->m_MenuBackground.ChangePosition(CMenuBackground::POS_SETTINGS_GENERAL);
		RenderSettingsGeneral(MainView);
	}
	else if(g_Config.m_UiSettingsPage == SETTINGS_PLAYER)
	{
		GameClient()->m_MenuBackground.ChangePosition(CMenuBackground::POS_SETTINGS_PLAYER);
		RenderSettingsPlayer(MainView);
	}
	else if(g_Config.m_UiSettingsPage == SETTINGS_TEE)
	{
		GameClient()->m_MenuBackground.ChangePosition(CMenuBackground::POS_SETTINGS_TEE);
		if(Client()->IsSixup())
			RenderSettingsTee7(MainView);
		else
			RenderSettingsTee(MainView);
	}
	else if(g_Config.m_UiSettingsPage == SETTINGS_APPEARANCE)
	{
		GameClient()->m_MenuBackground.ChangePosition(CMenuBackground::POS_SETTINGS_APPEARANCE);
		RenderSettingsAppearance(MainView);
	}
	else if(g_Config.m_UiSettingsPage == SETTINGS_CONTROLS)
	{
		GameClient()->m_MenuBackground.ChangePosition(CMenuBackground::POS_SETTINGS_CONTROLS);
		m_MenusSettingsControls.Render(MainView);
	}
	else if(g_Config.m_UiSettingsPage == SETTINGS_GRAPHICS)
	{
		GameClient()->m_MenuBackground.ChangePosition(CMenuBackground::POS_SETTINGS_GRAPHICS);
		RenderSettingsGraphics(MainView);
	}
	else if(g_Config.m_UiSettingsPage == SETTINGS_SOUND)
	{
		GameClient()->m_MenuBackground.ChangePosition(CMenuBackground::POS_SETTINGS_SOUND);
		RenderSettingsSound(MainView);
	}
	else if(g_Config.m_UiSettingsPage == SETTINGS_DDNET)
	{
		GameClient()->m_MenuBackground.ChangePosition(CMenuBackground::POS_SETTINGS_DDNET);
		RenderSettingsDDNet(MainView);
	}
	else if(g_Config.m_UiSettingsPage == SETTINGS_ASSETS)
	{
		GameClient()->m_MenuBackground.ChangePosition(CMenuBackground::POS_SETTINGS_ASSETS);
		RenderSettingsAssets(MainView);
	}
	else if(g_Config.m_UiSettingsPage == SETTINGS_WANTED)
		{
			GameClient()->m_MenuBackground.ChangePosition(CMenuBackground::POS_SETTINGS_ASSETS);
			RenderSettingsWanted(MainView);
		}
		else if(g_Config.m_UiSettingsPage == SETTINGS_CREDITS)
	{
		GameClient()->m_MenuBackground.ChangePosition(CMenuBackground::POS_SETTINGS_CREDITS);
		RenderSettingsCredits(MainView);
	}
	else
	{
		dbg_assert_failed("ui_settings_page invalid");
	}

	if(NeedRestart)
	{
		CUIRect RestartWarning, RestartButton;
		RestartBar.VSplitRight(125.0f, &RestartWarning, &RestartButton);
		RestartWarning.VSplitRight(10.0f, &RestartWarning, nullptr);
		if(m_NeedRestartUpdate)
		{
			TextRender()->TextColor(1.0f, 0.4f, 0.4f, 1.0f);
			Ui()->DoLabel(&RestartWarning, Localize("DDNet Client needs to be restarted to complete update!"), 14.0f, TEXTALIGN_ML);
			TextRender()->TextColor(1.0f, 1.0f, 1.0f, 1.0f);
		}
		else
		{
			Ui()->DoLabel(&RestartWarning, Localize("You must restart the game for all settings to take effect."), 14.0f, TEXTALIGN_ML);
		}

		static CButtonContainer s_RestartButton;
		if(DoButton_Menu(&s_RestartButton, Localize("Restart"), 0, &RestartButton))
		{
			if(Client()->State() == IClient::STATE_ONLINE || GameClient()->Editor()->HasUnsavedData())
			{
				m_Popup = POPUP_RESTART;
			}
			else
			{
				Client()->Restart();
			}
		}
	}
}

bool CMenus::RenderHslaScrollbars(CUIRect *pRect, unsigned int *pColor, bool Alpha, float DarkestLight)
{
	const unsigned PrevPackedColor = *pColor;
	ColorHSLA Color(*pColor, Alpha);
	const ColorHSLA OriginalColor = Color;
	const char *apLabels[] = {Localize("Hue"), Localize("Sat."), Localize("Lht."), Localize("Alpha")};
	const float SizePerEntry = 20.0f;
	const float MarginPerEntry = 5.0f;
	const float PreviewMargin = 2.5f;
	const float PreviewHeight = 40.0f + 2 * PreviewMargin;
	const float OffY = (SizePerEntry + MarginPerEntry) * (3 + (Alpha ? 1 : 0)) - PreviewHeight;

	CUIRect Preview;
	pRect->VSplitLeft(PreviewHeight, &Preview, pRect);
	Preview.HSplitTop(OffY / 2.0f, nullptr, &Preview);
	Preview.HSplitTop(PreviewHeight, &Preview, nullptr);

	Preview.Draw(ColorRGBA(0.15f, 0.15f, 0.15f, 1.0f), IGraphics::CORNER_ALL, 4.0f + PreviewMargin);
	Preview.Margin(PreviewMargin, &Preview);
	Preview.Draw(color_cast<ColorRGBA>(Color.UnclampLighting(DarkestLight)), IGraphics::CORNER_ALL, 4.0f + PreviewMargin);

	auto &&RenderHueRect = [&](CUIRect *pColorRect) {
		float CurXOff = pColorRect->x;
		const float SizeColor = pColorRect->w / 6;

		// red to yellow
		{
			Graphics()->SetColor4(
				ColorRGBA(1, 0, 0, 1),
				ColorRGBA(1, 1, 0, 1),
				ColorRGBA(1, 1, 0, 1),
				ColorRGBA(1, 0, 0, 1));

			IGraphics::CFreeformItem Freeform(
				CurXOff, pColorRect->y,
				CurXOff + SizeColor, pColorRect->y,
				CurXOff, pColorRect->y + pColorRect->h,
				CurXOff + SizeColor, pColorRect->y + pColorRect->h);
			Graphics()->QuadsDrawFreeform(&Freeform, 1);
		}

		// yellow to green
		CurXOff += SizeColor;
		{
			Graphics()->SetColor4(
				ColorRGBA(1, 1, 0, 1),
				ColorRGBA(0, 1, 0, 1),
				ColorRGBA(0, 1, 0, 1),
				ColorRGBA(1, 1, 0, 1));

			IGraphics::CFreeformItem Freeform(
				CurXOff, pColorRect->y,
				CurXOff + SizeColor, pColorRect->y,
				CurXOff, pColorRect->y + pColorRect->h,
				CurXOff + SizeColor, pColorRect->y + pColorRect->h);
			Graphics()->QuadsDrawFreeform(&Freeform, 1);
		}

		CurXOff += SizeColor;
		// green to turquoise
		{
			Graphics()->SetColor4(
				ColorRGBA(0, 1, 0, 1),
				ColorRGBA(0, 1, 1, 1),
				ColorRGBA(0, 1, 1, 1),
				ColorRGBA(0, 1, 0, 1));

			IGraphics::CFreeformItem Freeform(
				CurXOff, pColorRect->y,
				CurXOff + SizeColor, pColorRect->y,
				CurXOff, pColorRect->y + pColorRect->h,
				CurXOff + SizeColor, pColorRect->y + pColorRect->h);
			Graphics()->QuadsDrawFreeform(&Freeform, 1);
		}

		CurXOff += SizeColor;
		// turquoise to blue
		{
			Graphics()->SetColor4(
				ColorRGBA(0, 1, 1, 1),
				ColorRGBA(0, 0, 1, 1),
				ColorRGBA(0, 0, 1, 1),
				ColorRGBA(0, 1, 1, 1));

			IGraphics::CFreeformItem Freeform(
				CurXOff, pColorRect->y,
				CurXOff + SizeColor, pColorRect->y,
				CurXOff, pColorRect->y + pColorRect->h,
				CurXOff + SizeColor, pColorRect->y + pColorRect->h);
			Graphics()->QuadsDrawFreeform(&Freeform, 1);
		}

		CurXOff += SizeColor;
		// blue to purple
		{
			Graphics()->SetColor4(
				ColorRGBA(0, 0, 1, 1),
				ColorRGBA(1, 0, 1, 1),
				ColorRGBA(1, 0, 1, 1),
				ColorRGBA(0, 0, 1, 1));

			IGraphics::CFreeformItem Freeform(
				CurXOff, pColorRect->y,
				CurXOff + SizeColor, pColorRect->y,
				CurXOff, pColorRect->y + pColorRect->h,
				CurXOff + SizeColor, pColorRect->y + pColorRect->h);
			Graphics()->QuadsDrawFreeform(&Freeform, 1);
		}

		CurXOff += SizeColor;
		// purple to red
		{
			Graphics()->SetColor4(
				ColorRGBA(1, 0, 1, 1),
				ColorRGBA(1, 0, 0, 1),
				ColorRGBA(1, 0, 0, 1),
				ColorRGBA(1, 0, 1, 1));

			IGraphics::CFreeformItem Freeform(
				CurXOff, pColorRect->y,
				CurXOff + SizeColor, pColorRect->y,
				CurXOff, pColorRect->y + pColorRect->h,
				CurXOff + SizeColor, pColorRect->y + pColorRect->h);
			Graphics()->QuadsDrawFreeform(&Freeform, 1);
		}
	};

	auto &&RenderSaturationRect = [&](CUIRect *pColorRect, const ColorRGBA &CurColor) {
		ColorHSLA LeftColor = color_cast<ColorHSLA>(CurColor);
		ColorHSLA RightColor = color_cast<ColorHSLA>(CurColor);

		LeftColor.s = 0.0f;
		RightColor.s = 1.0f;

		const ColorRGBA LeftColorRGBA = color_cast<ColorRGBA>(LeftColor);
		const ColorRGBA RightColorRGBA = color_cast<ColorRGBA>(RightColor);

		Graphics()->SetColor4(LeftColorRGBA, RightColorRGBA, RightColorRGBA, LeftColorRGBA);

		IGraphics::CFreeformItem Freeform(
			pColorRect->x, pColorRect->y,
			pColorRect->x + pColorRect->w, pColorRect->y,
			pColorRect->x, pColorRect->y + pColorRect->h,
			pColorRect->x + pColorRect->w, pColorRect->y + pColorRect->h);
		Graphics()->QuadsDrawFreeform(&Freeform, 1);
	};

	auto &&RenderLightingRect = [&](CUIRect *pColorRect, const ColorRGBA &CurColor) {
		ColorHSLA LeftColor = color_cast<ColorHSLA>(CurColor);
		ColorHSLA RightColor = color_cast<ColorHSLA>(CurColor);

		LeftColor.l = DarkestLight;
		RightColor.l = 1.0f;

		const ColorRGBA LeftColorRGBA = color_cast<ColorRGBA>(LeftColor);
		const ColorRGBA RightColorRGBA = color_cast<ColorRGBA>(RightColor);

		Graphics()->SetColor4(LeftColorRGBA, RightColorRGBA, RightColorRGBA, LeftColorRGBA);

		IGraphics::CFreeformItem Freeform(
			pColorRect->x, pColorRect->y,
			pColorRect->x + pColorRect->w, pColorRect->y,
			pColorRect->x, pColorRect->y + pColorRect->h,
			pColorRect->x + pColorRect->w, pColorRect->y + pColorRect->h);
		Graphics()->QuadsDrawFreeform(&Freeform, 1);
	};

	auto &&RenderAlphaRect = [&](CUIRect *pColorRect, const ColorRGBA &CurColorFull) {
		const ColorRGBA LeftColorRGBA = color_cast<ColorRGBA>(color_cast<ColorHSLA>(CurColorFull).WithAlpha(0.0f));
		const ColorRGBA RightColorRGBA = color_cast<ColorRGBA>(color_cast<ColorHSLA>(CurColorFull).WithAlpha(1.0f));

		Graphics()->SetColor4(LeftColorRGBA, RightColorRGBA, RightColorRGBA, LeftColorRGBA);

		IGraphics::CFreeformItem Freeform(
			pColorRect->x, pColorRect->y,
			pColorRect->x + pColorRect->w, pColorRect->y,
			pColorRect->x, pColorRect->y + pColorRect->h,
			pColorRect->x + pColorRect->w, pColorRect->y + pColorRect->h);
		Graphics()->QuadsDrawFreeform(&Freeform, 1);
	};

	for(int i = 0; i < 3 + Alpha; i++)
	{
		CUIRect Button, Label;
		pRect->HSplitTop(SizePerEntry, &Button, pRect);
		pRect->HSplitTop(MarginPerEntry, nullptr, pRect);
		Button.VSplitLeft(140.0f, &Label, &Button);
		Label.VMargin(10.0f, &Label);

		Button.Draw(ColorRGBA(0.15f, 0.15f, 0.15f, 1.0f), IGraphics::CORNER_ALL, 1.0f);

		CUIRect Rail;
		Button.Margin(2.0f, &Rail);

		char aBuf[32];

		// Hue
		if(i == 0)
			str_format(aBuf, sizeof(aBuf), "%s: %.1f° (%03d)", apLabels[i], Color[i] * 360.0f, round_to_int(Color[i] * 255.0f));
		// Lht
		else if(i == 2)
		{
			// handle internal light clamping, see `UnclampLighting`
			float Lht = DarkestLight + Color[i] * (1.0f - DarkestLight);
			str_format(aBuf, sizeof(aBuf), "%s: %.1f%% (%03d)", apLabels[i], Lht * 100.0f, round_to_int(Color[i] * 255.0f));
		}
		// Sat and Alpha
		else
			str_format(aBuf, sizeof(aBuf), "%s: %.1f%% (%03d)", apLabels[i], Color[i] * 100.0f, round_to_int(Color[i] * 255.0f));
		Ui()->DoLabel(&Label, aBuf, 12.0f, TEXTALIGN_ML);

		ColorRGBA HandleColor;
		Graphics()->TextureClear();
		Graphics()->TrianglesBegin();
		if(i == 0)
		{
			RenderHueRect(&Rail);
			HandleColor = color_cast<ColorRGBA>(ColorHSLA(Color.h, 1.0f, 0.5f, 1.0f));
		}
		else if(i == 1)
		{
			RenderSaturationRect(&Rail, color_cast<ColorRGBA>(ColorHSLA(Color.h, 1.0f, 0.5f, 1.0f)));
			HandleColor = color_cast<ColorRGBA>(ColorHSLA(Color.h, Color.s, 0.5f, 1.0f));
		}
		else if(i == 2)
		{
			RenderLightingRect(&Rail, color_cast<ColorRGBA>(ColorHSLA(Color.h, Color.s, 0.5f, 1.0f)));
			HandleColor = color_cast<ColorRGBA>(ColorHSLA(Color.h, Color.s, Color.l, 1.0f).UnclampLighting(DarkestLight));
		}
		else if(i == 3)
		{
			RenderAlphaRect(&Rail, color_cast<ColorRGBA>(ColorHSLA(Color.h, Color.s, Color.l, 1.0f).UnclampLighting(DarkestLight)));
			HandleColor = color_cast<ColorRGBA>(Color.UnclampLighting(DarkestLight));
		}
		Graphics()->TrianglesEnd();

		Color[i] = Ui()->DoScrollbarH(&((char *)pColor)[i], &Button, Color[i], &HandleColor);
	}

	if(OriginalColor != Color)
	{
		*pColor = Color.Pack(Alpha);
	}
	return PrevPackedColor != *pColor;
}

void CMenus::RenderSettingsWanted(CUIRect MainView)
{
        static int s_SelectedSection = 0;
        static int s_SelectedProfile = 0;
        static CButtonContainer s_aSectionButtons[6];
        static CButtonContainer s_aProfileButtons[4];
        static const char *apSections[] = {"AVOID", "VISUALS", "AIM", "MISC", "TAS", "SETTINGS"};
        static const char *apProfiles[] = {"Legit", "Blatant", "Basic", "Fent Bot"};

        CUIRect TabBar, Button;
        Ui()->DoLabel(&MainView, "WANTED CLIENT", 24.0f, TEXTALIGN_TL);
        MainView.HSplitTop(38.0f, nullptr, &MainView);
        MainView.HSplitTop(30.0f, &TabBar, &MainView);
        const float TabWidth = TabBar.w / 6.0f;
        const ColorRGBA WantedTabInactive(0.12f, 0.12f, 0.14f, 0.95f);
        const ColorRGBA WantedTabActive(0.45f, 0.02f, 0.04f, 1.0f);
        const ColorRGBA WantedTabHover(0.65f, 0.04f, 0.06f, 1.0f);

        for(int i = 0; i < 6; i++)
        {
                TabBar.VSplitLeft(TabWidth, &Button, &TabBar);
                const int Corners = i == 0 ? IGraphics::CORNER_L : (i == 5 ? IGraphics::CORNER_R : IGraphics::CORNER_NONE);
                if(DoButton_MenuTab(&s_aSectionButtons[i], apSections[i], s_SelectedSection == i, &Button, Corners, nullptr, &WantedTabInactive, &WantedTabActive, &WantedTabHover, 4.0f))
                        s_SelectedSection = i;
        }

        MainView.HSplitTop(20.0f, nullptr, &MainView);
        if(s_SelectedSection == 0)
        {
                Ui()->DoLabel(&MainView, "AVOID - visual profiles only", 18.0f, TEXTALIGN_TL);
                MainView.HSplitTop(30.0f, nullptr, &MainView);
                const float ProfileWidth = MainView.w / 4.0f;
                for(int i = 0; i < 4; i++)
                {
                        MainView.VSplitLeft(ProfileWidth, &Button, &MainView);
                        const int Corners = i == 0 ? IGraphics::CORNER_L : (i == 3 ? IGraphics::CORNER_R : IGraphics::CORNER_NONE);
                        if(DoButton_MenuTab(&s_aProfileButtons[i], apProfiles[i], s_SelectedProfile == i, &Button, Corners, nullptr, &WantedTabInactive, &WantedTabActive, &WantedTabHover, 4.0f))
                                s_SelectedProfile = i;
                }
                MainView.HSplitTop(16.0f, nullptr, &MainView);
                Ui()->DoLabel(&MainView, "Selected profile affects appearance only.", 14.0f, TEXTALIGN_TL);
        }
        else if(s_SelectedSection == 1)
        {
                CUIRect LeftView, RightView;
                MainView.VSplitMid(&LeftView, &RightView, 20.0f);
                const float LineSize = 20.0f;
                Ui()->DoLabel(&LeftView, "HUD", 20.0f, TEXTALIGN_TL);
                LeftView.HSplitTop(30.0f, nullptr, &LeftView);
                DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_ClShowhud, Localize("Show ingame HUD"), &g_Config.m_ClShowhud, &LeftView, LineSize);
                DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_ClShowhudHealthAmmo, Localize("Show health, shields and ammo"), &g_Config.m_ClShowhudHealthAmmo, &LeftView, LineSize);
                DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_ClShowhudScore, Localize("Show score"), &g_Config.m_ClShowhudScore, &LeftView, LineSize);
                DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_ClShowLocalTimeAlways, Localize("Show local time always"), &g_Config.m_ClShowLocalTimeAlways, &LeftView, LineSize);
                DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_ClShowhudSpectatorCount, Localize("Show number of spectators"), &g_Config.m_ClShowhudSpectatorCount, &LeftView, LineSize);
                DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_ClShowhudDummyActions, Localize("Show dummy actions"), &g_Config.m_ClShowhudDummyActions, &LeftView, LineSize);
                Ui()->DoLabel(&RightView, "DDRace HUD", 20.0f, TEXTALIGN_TL);
                RightView.HSplitTop(30.0f, nullptr, &RightView);
                DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_ClShowhudDDRace, Localize("Show DDRace HUD"), &g_Config.m_ClShowhudDDRace, &RightView, LineSize);
                if(g_Config.m_ClShowhudDDRace)
                        DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_ClShowhudJumpsIndicator, Localize("Show jumps indicator"), &g_Config.m_ClShowhudJumpsIndicator, &RightView, LineSize);
                DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_ClShowhudPlayerPosition, Localize("Show player position"), &g_Config.m_ClShowhudPlayerPosition, &RightView, LineSize);
                DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_ClShowhudPlayerSpeed, Localize("Show player speed"), &g_Config.m_ClShowhudPlayerSpeed, &RightView, LineSize);
                DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_ClShowhudPlayerAngle, Localize("Show player target angle"), &g_Config.m_ClShowhudPlayerAngle, &RightView, LineSize);
        }
        else if(s_SelectedSection == 2)
                Ui()->DoLabel(&MainView, "AIM - crosshair appearance and display settings only.", 16.0f, TEXTALIGN_TL);
        else if(s_SelectedSection == 3)
                Ui()->DoLabel(&MainView, "MISC - additional client interface options.", 16.0f, TEXTALIGN_TL);
        else if(s_SelectedSection == 4)
        {
                static CButtonContainer s_StartRecordingButton;
                static CButtonContainer s_StopRecordingButton;
                static CButtonContainer s_PlayRecordingButton;
                static CButtonContainer s_StopPlaybackButton;
                static CButtonContainer s_SaveRecordingButton;
                static CButtonContainer s_LoadRecordingButton;
                static CButtonContainer s_DeleteRecordingButton;
                static const char *s_pFeedback = "";

                const bool Offline = Client()->State() == IClient::STATE_OFFLINE;
                const CTas::EState TasState = GameClient()->m_Tas.GetState();

                Ui()->DoLabel(&MainView, "TAS - Tool-Assisted Speedrun", 20.0f, TEXTALIGN_TL);
                MainView.HSplitTop(30.0f, nullptr, &MainView);

                const char *pState = "IDLE";
                if(TasState == CTas::EState::RECORDING)
                        pState = "RECORDING";
                else if(TasState == CTas::EState::PLAYING)
                        pState = "PLAYING";

                Ui()->DoLabel(&MainView, pState, 16.0f, TEXTALIGN_TL);

                char aFrameCount[64];
                str_format(aFrameCount, sizeof(aFrameCount), "Recorded frames: %d", GameClient()->m_Tas.GetFrameCount());
                MainView.HSplitTop(24.0f, nullptr, &MainView);
                Ui()->DoLabel(&MainView, aFrameCount, 14.0f, TEXTALIGN_TL);

                MainView.HSplitTop(12.0f, nullptr, &MainView);

                CUIRect LeftView, RightView, TasButton;
                MainView.VSplitMid(&LeftView, &RightView, 20.0f);

                Ui()->DoLabel(&LeftView, "RECORDING", 16.0f, TEXTALIGN_TL);
                LeftView.HSplitTop(28.0f, nullptr, &LeftView);

                LeftView.HSplitTop(32.0f, &TasButton, &LeftView);
                Button.VMargin(4.0f, &TasButton);
                if(DoButton_Menu(&s_StartRecordingButton, "START RECORDING", 0, &TasButton) &&
                        Offline && TasState == CTas::EState::IDLE)
                {
                        GameClient()->m_Tas.StartRecording();
                        s_pFeedback = "Recording started.";
                }

                LeftView.HSplitTop(38.0f, &TasButton, &LeftView);
                Button.VMargin(4.0f, &TasButton);
                if(DoButton_Menu(&s_StopRecordingButton, "STOP RECORDING", 0, &TasButton) &&
                        TasState == CTas::EState::RECORDING)
                {
                        GameClient()->m_Tas.StopRecording();
                        s_pFeedback = "Recording stopped.";
                }

                LeftView.HSplitTop(38.0f, &TasButton, &LeftView);
                Button.VMargin(4.0f, &TasButton);
                if(DoButton_Menu(&s_PlayRecordingButton, "PLAY RECORDING", 0, &TasButton) &&
                        Offline && TasState == CTas::EState::IDLE &&
                        GameClient()->m_Tas.GetFrameCount() > 0)
                {
                        GameClient()->m_Tas.StartPlayback();
                        s_pFeedback = "Playback started.";
                }

                LeftView.HSplitTop(38.0f, &TasButton, &LeftView);
                Button.VMargin(4.0f, &TasButton);
                if(DoButton_Menu(&s_StopPlaybackButton, "STOP PLAYBACK", 0, &TasButton) &&
                        TasState == CTas::EState::PLAYING)
                {
                        GameClient()->m_Tas.StopPlayback();
                        s_pFeedback = "Playback stopped.";
                }

                Ui()->DoLabel(&RightView, "RECORDING FILE", 16.0f, TEXTALIGN_TL);
                RightView.HSplitTop(28.0f, nullptr, &RightView);

                RightView.HSplitTop(32.0f, &TasButton, &RightView);
                Button.VMargin(4.0f, &TasButton);
                if(DoButton_Menu(&s_SaveRecordingButton, "SAVE RECORDING", 0, &TasButton) &&
                        TasState == CTas::EState::IDLE)
                {
                        s_pFeedback = GameClient()->m_Tas.SaveRecording() ?
                                "Recording saved." : "Could not save recording.";
                }

                RightView.HSplitTop(38.0f, &TasButton, &RightView);
                Button.VMargin(4.0f, &TasButton);
                if(DoButton_Menu(&s_LoadRecordingButton, "LOAD RECORDING", 0, &TasButton) &&
                        TasState == CTas::EState::IDLE)
                {
                        s_pFeedback = GameClient()->m_Tas.LoadRecording() ?
                                "Recording loaded." : "Could not load recording.";
                }

                RightView.HSplitTop(38.0f, &TasButton, &RightView);
                Button.VMargin(4.0f, &TasButton);
                if(DoButton_Menu(&s_DeleteRecordingButton, "DELETE RECORDING", 0, &TasButton) &&
                        TasState == CTas::EState::IDLE)
                {
                        s_pFeedback = GameClient()->m_Tas.DeleteRecording() ?
                                "Recording deleted." : "Could not delete recording.";
                }

                MainView.HSplitTop(12.0f, nullptr, &MainView);
                Ui()->DoLabel(&MainView, s_pFeedback, 14.0f, TEXTALIGN_TL);

                MainView.HSplitTop(22.0f, nullptr, &MainView);
                Ui()->DoLabel(&MainView, Offline ?
                        "Offline mode: recording and playback available." :
                        "Recording and playback are available only offline.",
                        14.0f, TEXTALIGN_TL);
        }
        else
                Ui()->DoLabel(&MainView, "SETTINGS - WANTED client preferences.", 16.0f, TEXTALIGN_TL);
}
