#include "VectorIcons.h"

#include <array>
#include <cmath>
#include <imgui_internal.h>

#include "Utils/UI.h"

namespace
{
	// SKX Shaders logo: blood drop outline, normalised so height == 1; width == kBottleAspect.
	// (Replaces the Bottled Shaders bottle, whose artwork is not licensed for forks.)
	constexpr std::array<ImVec2, 40> kBottleOutline = { {
		ImVec2(0.3452f, 0.0000f), ImVec2(0.3465f, 0.0062f), ImVec2(0.3531f, 0.0245f), ImVec2(0.3673f, 0.0545f),
		ImVec2(0.3901f, 0.0955f), ImVec2(0.4212f, 0.1464f), ImVec2(0.4595f, 0.2061f), ImVec2(0.5029f, 0.2730f),
		ImVec2(0.5484f, 0.3455f), ImVec2(0.5928f, 0.4218f), ImVec2(0.6324f, 0.5000f), ImVec2(0.6638f, 0.5782f),
		ImVec2(0.6840f, 0.6545f), ImVec2(0.6904f, 0.7270f), ImVec2(0.6815f, 0.7939f), ImVec2(0.6567f, 0.8536f),
		ImVec2(0.6164f, 0.9045f), ImVec2(0.5622f, 0.9455f), ImVec2(0.4967f, 0.9755f), ImVec2(0.4230f, 0.9938f),
		ImVec2(0.3452f, 1.0000f), ImVec2(0.2674f, 0.9938f), ImVec2(0.1937f, 0.9755f), ImVec2(0.1282f, 0.9455f),
		ImVec2(0.0740f, 0.9045f), ImVec2(0.0337f, 0.8536f), ImVec2(0.0089f, 0.7939f), ImVec2(0.0000f, 0.7270f),
		ImVec2(0.0064f, 0.6545f), ImVec2(0.0266f, 0.5782f), ImVec2(0.0580f, 0.5000f), ImVec2(0.0977f, 0.4218f),
		ImVec2(0.1420f, 0.3455f), ImVec2(0.1875f, 0.2730f), ImVec2(0.2309f, 0.2061f), ImVec2(0.2692f, 0.1464f),
		ImVec2(0.3003f, 0.0955f), ImVec2(0.3231f, 0.0545f), ImVec2(0.3373f, 0.0245f), ImVec2(0.3439f, 0.0062f) } };

	// Highlight arc inside the drop (drawn open, not closed).
	constexpr std::array<ImVec2, 7> kBottleCap = { {
		ImVec2(0.1573f, 0.7484f), ImVec2(0.1756f, 0.7860f), ImVec2(0.2013f, 0.8189f), ImVec2(0.2334f, 0.8458f),
		ImVec2(0.2703f, 0.8654f), ImVec2(0.3105f, 0.8770f), ImVec2(0.3522f, 0.8799f) } };

	// The action icons are transcribed from 24x24 artwork with a 2px stroke.
	constexpr float kSourceGrid = 24.0f;
	constexpr float kSourceStroke = 2.0f;

	constexpr float kIconStrokeRatio = kSourceStroke / kSourceGrid;
	constexpr float kBottleStrokeRatio = 0.075f;

	// Below this height the cap detail collapses into a blob, so it is dropped.
	constexpr float kBottleCapMinHeight = 40.0f;

	float ResolveThickness(float thickness, float reference, float ratio)
	{
		return thickness > 0.0f ? thickness : ImMax(1.0f, reference * ratio);
	}

	/** @brief Maps a point from the 24x24 source grid into the destination square. */
	struct GridMapper
	{
		ImVec2 origin;
		float scale;

		ImVec2 operator()(float x, float y) const
		{
			return ImVec2(origin.x + x * scale, origin.y + y * scale);
		}
	};

	void StrokePolyline(ImDrawList* drawList, const ImVec2* points, int count, ImU32 color, float thickness, bool closed)
	{
		drawList->AddPolyline(points, count, color, closed ? ImDrawFlags_Closed : ImDrawFlags_None, thickness);
	}

	void DrawSaveIcon(ImDrawList* drawList, const GridMapper& g, ImU32 color, float thickness)
	{
		// Outer body: notched top-left corner, clipped top-right corner.
		const std::array<ImVec2, 7> body = { { g(8, 4), g(4, 4), g(4, 20), g(20, 20), g(20, 8), g(16, 4), g(14, 4) } };
		StrokePolyline(drawList, body.data(), static_cast<int>(body.size()), color, thickness, false);

		// Shutter.
		const std::array<ImVec2, 4> shutter = { { g(8, 4), g(8, 8), g(14, 8), g(14, 4) } };
		StrokePolyline(drawList, shutter.data(), static_cast<int>(shutter.size()), color, thickness, true);

		// Label knob.
		drawList->AddCircle(g(12, 14), 2.0f * g.scale, color, 0, thickness);
	}

	void DrawReloadIcon(ImDrawList* drawList, const GridMapper& g, ImU32 color, float thickness)
	{
		// Three-quarter ring opening at the top, then a tail running off to the right.
		drawList->PathArcTo(g(11.5f, 13.5f), 7.5f * g.scale, 0.0f, IM_PI * 1.5f, 32);
		drawList->PathLineTo(g(20, 6));
		drawList->PathStroke(color, ImDrawFlags_None, thickness);

		// Arrow head on the tail.
		const std::array<ImVec2, 3> head = { { g(17, 3), g(20, 6), g(17, 9) } };
		StrokePolyline(drawList, head.data(), static_cast<int>(head.size()), color, thickness, false);
	}

	void DrawRefreshIcon(ImDrawList* drawList, const GridMapper& g, ImU32 color, float thickness)
	{
		drawList->AddCircle(g(12, 12), 10.0f * g.scale, color, 0, thickness);

		// Upper arm: runs right, then turns down.
		drawList->PathLineTo(g(8, 8));
		drawList->PathLineTo(g(14, 8));
		drawList->PathArcTo(g(14, 10), 2.0f * g.scale, -IM_PI * 0.5f, 0.0f, 8);
		drawList->PathLineTo(g(16, 11));
		drawList->PathStroke(color, ImDrawFlags_None, thickness);

		const std::array<ImVec2, 3> upperHead = { { g(10, 6), g(8, 8), g(10, 10) } };
		StrokePolyline(drawList, upperHead.data(), static_cast<int>(upperHead.size()), color, thickness, false);

		// Lower arm: runs left, then turns up.
		drawList->PathLineTo(g(16, 16));
		drawList->PathLineTo(g(10, 16));
		drawList->PathArcTo(g(10, 14), 2.0f * g.scale, IM_PI * 0.5f, IM_PI, 8);
		drawList->PathLineTo(g(8, 13));
		drawList->PathStroke(color, ImDrawFlags_None, thickness);

		const std::array<ImVec2, 3> lowerHead = { { g(14, 18), g(16, 16), g(14, 14) } };
		StrokePolyline(drawList, lowerHead.data(), static_cast<int>(lowerHead.size()), color, thickness, false);
	}

	void DrawStarIcon(ImDrawList* drawList, const GridMapper& g, ImU32 color, float thickness, bool filled)
	{
		std::array<ImVec2, 10> points{};
		for (size_t i = 0; i < points.size(); ++i) {
			const float angle = -IM_PI * 0.5f + static_cast<float>(i) * IM_PI / 5.0f;
			const float radius = (i % 2 == 0) ? 9.5f : 4.0f;
			points[i] = g(12.0f + std::cos(angle) * radius, 12.5f + std::sin(angle) * radius);
		}
		if (filled)
			drawList->AddConcavePolyFilled(points.data(), static_cast<int>(points.size()), color);
		StrokePolyline(drawList, points.data(), static_cast<int>(points.size()), color, thickness, true);
	}

	void DrawCloseIcon(ImDrawList* drawList, const GridMapper& g, ImU32 color, float thickness)
	{
		drawList->AddLine(g(6, 6), g(18, 18), color, thickness);
		drawList->AddLine(g(18, 6), g(6, 18), color, thickness);
	}

	void DrawSidePanelIcon(ImDrawList* drawList, const GridMapper& g, ImU32 color, float thickness)
	{
		drawList->AddRect(g(3, 4), g(21, 20), color, 2.0f * g.scale, 0, thickness);
		drawList->AddRectFilled(g(3, 4), g(10, 20), color, 2.0f * g.scale, ImDrawFlags_RoundCornersLeft);
	}

	void DrawCenteredIcon(ImDrawList* drawList, const GridMapper& g, ImU32 color, float thickness)
	{
		drawList->AddRect(g(3, 4), g(21, 20), color, 2.0f * g.scale, 0, thickness);
		drawList->AddRectFilled(g(7, 8), g(17, 16), color, 1.0f * g.scale);
	}

	void DrawMenuIcon(ImDrawList* drawList, const GridMapper& g, ImU32 color, float thickness)
	{
		for (const float y : { 6.0f, 12.0f, 18.0f })
			drawList->AddLine(g(4, y), g(20, y), color, thickness);
	}

	/** @brief Width of an icon + label group, or of the label alone when there is no icon. */
	float MeasureIconLabel(Util::Icons::Kind kind, const char* label, float iconSize, float gap)
	{
		const float textWidth = ImGui::CalcTextSize(label, nullptr, true).x;
		return kind == Util::Icons::Kind::None ? textWidth : iconSize + gap + textWidth;
	}
}

namespace Util::Icons
{
	void DrawBottle(ImDrawList* drawList, const ImVec2& topLeft, float height, ImU32 color, float thickness)
	{
		if (!drawList || height <= 0.0f)
			return;

		const float stroke = ResolveThickness(thickness, height, kBottleStrokeRatio);

		std::array<ImVec2, kBottleOutline.size()> outline{};
		for (size_t i = 0; i < kBottleOutline.size(); ++i)
			outline[i] = ImVec2(topLeft.x + kBottleOutline[i].x * height, topLeft.y + kBottleOutline[i].y * height);
		StrokePolyline(drawList, outline.data(), static_cast<int>(outline.size()), color, stroke, true);

		if (height >= kBottleCapMinHeight) {
			std::array<ImVec2, kBottleCap.size()> cap{};
			for (size_t i = 0; i < kBottleCap.size(); ++i)
				cap[i] = ImVec2(topLeft.x + kBottleCap[i].x * height, topLeft.y + kBottleCap[i].y * height);
			StrokePolyline(drawList, cap.data(), static_cast<int>(cap.size()), color, stroke * 0.8f, false);
		}
	}

	void Draw(ImDrawList* drawList, Kind kind, const ImVec2& topLeft, float size, ImU32 color, float thickness)
	{
		if (!drawList || size <= 0.0f || kind == Kind::None)
			return;

		const GridMapper g{ topLeft, size / kSourceGrid };
		const float stroke = ResolveThickness(thickness, size, kIconStrokeRatio);

		switch (kind) {
		case Kind::Save:
			DrawSaveIcon(drawList, g, color, stroke);
			break;
		case Kind::Reload:
			DrawReloadIcon(drawList, g, color, stroke);
			break;
		case Kind::Refresh:
			DrawRefreshIcon(drawList, g, color, stroke);
			break;
		case Kind::Star:
		case Kind::StarFilled:
			DrawStarIcon(drawList, g, color, stroke, kind == Kind::StarFilled);
			break;
		case Kind::Close:
			DrawCloseIcon(drawList, g, color, stroke);
			break;
		case Kind::SidePanel:
			DrawSidePanelIcon(drawList, g, color, stroke);
			break;
		case Kind::Centered:
			DrawCenteredIcon(drawList, g, color, stroke);
			break;
		case Kind::Menu:
			DrawMenuIcon(drawList, g, color, stroke);
			break;
		default:
			break;
		}
	}

	bool Button(const char* label, Kind kind, const ImVec2& size)
	{
		const auto& style = ImGui::GetStyle();
		const float iconSize = ImGui::GetFontSize();
		const float gap = style.ItemInnerSpacing.x;
		const float contentWidth = MeasureIconLabel(kind, label, iconSize, gap);

		ImVec2 buttonSize = size;
		if (buttonSize.x == 0.0f)
			buttonSize.x = contentWidth + style.FramePadding.x * 2.0f;
		if (buttonSize.y == 0.0f)
			buttonSize.y = ImGui::GetFrameHeight();

		// An empty label stops ImGui drawing the text itself; the ID still comes from `label`.
		ImGui::PushID(label);
		const bool pressed = ImGui::Button("##IconButton", buttonSize);
		ImGui::PopID();

		const ImVec2 rectMin = ImGui::GetItemRectMin();
		const ImVec2 rectSize = ImGui::GetItemRectSize();
		const ImU32 textColor = ImGui::GetColorU32(ImGuiCol_Text);
		ImDrawList* drawList = ImGui::GetWindowDrawList();

		float cursorX = rectMin.x + ImMax(style.FramePadding.x, (rectSize.x - contentWidth) * style.ButtonTextAlign.x);
		const float centerY = rectMin.y + rectSize.y * 0.5f;

		if (kind != Kind::None) {
			Draw(drawList, kind, ImVec2(cursorX, centerY - iconSize * 0.5f), iconSize, textColor);
			cursorX += iconSize + gap;
		}

		drawList->AddText(ImVec2(cursorX, centerY - ImGui::GetTextLineHeight() * 0.5f), textColor, label,
			ImGui::FindRenderedTextEnd(label));

		return pressed;
	}

	bool ButtonWithFlash(const char* label, Kind kind, const ImVec2& size, int flashDurationMs)
	{
		Util::ButtonFlashGuard flashGuard(label, flashDurationMs);
		const bool pressed = Button(label, kind, size);
		if (pressed)
			Util::NotifyButtonFlash(label);
		return pressed;
	}

	bool IconButton(const char* id, Kind kind, ImU32 color)
	{
		const float side = ImGui::GetFrameHeight();
		const bool pressed = ImGui::Button(id, ImVec2(side, side));
		const ImVec2 rectMin = ImGui::GetItemRectMin();
		const float iconSize = ImGui::GetFontSize() * 0.9f;
		const float inset = (side - iconSize) * 0.5f;
		Draw(ImGui::GetWindowDrawList(), kind, ImVec2(rectMin.x + inset, rectMin.y + inset), iconSize,
			color != 0 ? color : ImGui::GetColorU32(ImGuiCol_Text));
		return pressed;
	}
}
