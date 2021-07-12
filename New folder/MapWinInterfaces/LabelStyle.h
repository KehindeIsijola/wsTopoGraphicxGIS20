#pragma once

#include <string>
#include <vector>
#include "exceptionhelper.h"

// <copyright file="LabelStyle.cs" company="MapWindow OST">
//     Copyright (c) 
// </copyright>

namespace LegendControl
{
	using namespace MapWinGIS;

	/// <summary>
	/// A class to encapsulating label properties and drawing
	/// </summary>
	class LabelStyle : public MapWinGIS::ILabelCategory //.LabelCategoryClass
	{
		/// <summary>
		/// Initializes a new instance of the LabelStyle class
		/// </summary>
		/// <param name="cat">Label category to take the options from</param>
	public:
		LabelStyle(LabelCategory *cat);

		/// <summary>
		///  Returns the size of the string drawn with current options
		/// </summary>
		/// <param name="g">Graphics object on which the drawing is performed</param>
		/// <param name="s">Text string to measure</param>
		/// <param name="maxFontSize">This is maximum font size that will be used, larger values will be reduced to the given value</param>
		/// <returns>The size needed to draw the string</returns>
		Size MeasureString(Graphics *g, const std::wstring &s, int maxFontSize);

		/// <summary>
		/// Returns Color object initialized with the given OLE_COLOR and alpha value
		/// </summary>
		/// <param name="color">OLE COLOR as unsigned interger</param>
		/// <param name="alpha">alpha value</param>
		/// <returns>Color object</returns>
		Color GetColor(unsigned int color, int alpha);

		// Drawing of the label style
//		#region Region drawing
		/// <summary>
		/// Drawing of label using the label category options
		/// </summary>
		/// <param name="g">Graphics object to draw on</param>
		/// <param name="pntOrigin">The position to start drawing</param>
		/// <param name="s">A string to draw</param>
		/// <param name="useAlignment">Toggles usage of alignment options</param>
		/// <param name="maxFontSize">This is maximum font size that will be used, larger values will be reduced to the given value</param>
		Rectangle Draw(Graphics *g, System::Drawing::Point pntOrigin, const std::wstring &s, bool useAlignment, int maxFontSize);

		/// <summary>
		/// Returns string format for the text to draw based upon label alignment option
		/// </summary>
		/// <param name="alignment">MapWinGIS to convert</param>
		/// <returns>Net string format</returns>
	private:
		StringFormat *StringFormatByAlignment(MapWinGIS::tkLabelAlignment *alignment);

		/// <summary>
		/// Aligning the label rectangle around the point of origin
		/// </summary>
		/// <param name="r">Rectangle to align</param>
		/// <param name="alignment">Alignment option to apply</param>
		void AlignRectangle(Rectangle &r, tkLabelAlignment *alignment);

		/// <summary>
		/// Draws a frame for the label
		/// </summary>
		/// <param name="g">Graphics object to draw on</param>
		/// <param name="brush">Brush object to draw frame background</param>
		/// <param name="pen">Pen object to draw frame outline</param>
		/// <param name="rect">Rectangle to draw in</param>
		void DrawLabelFrame(Graphics *g, Brush *brush, Pen *pen, Rectangle rect);
//		#endregion

	public:
		tkLabelAlignment *getAlignment() const;
		void setAlignment(tkLabelAlignment *value);

		void Deserialize(const std::wstring &newVal);

		bool getEnabled() const;
		void setEnabled(bool value);

		std::wstring getExpression() const;
		void setExpression(const std::wstring &value);

		bool getFontBold() const;
		void setFontBold(bool value);

		unsigned int getFontColor() const;
		void setFontColor(unsigned int value);

		unsigned int getFontColor2() const;
		void setFontColor2(unsigned int value);

		tkLinearGradientMode *getFontGradientMode() const;
		void setFontGradientMode(tkLinearGradientMode *value);

		bool getFontItalic() const;
		void setFontItalic(bool value);

		std::wstring getFontName() const;
		void setFontName(const std::wstring &value);

		unsigned int getFontOutlineColor() const;
		void setFontOutlineColor(unsigned int value);

		bool getFontOutlineVisible() const;
		void setFontOutlineVisible(bool value);

		int getFontOutlineWidth() const;
		void setFontOutlineWidth(int value);

		int getFontSize() const;
		void setFontSize(int value);

		bool getFontStrikeOut() const;
		void setFontStrikeOut(bool value);

		int getFontTransparency() const;
		void setFontTransparency(int value);

		bool getFontUnderline() const;
		void setFontUnderline(bool value);

		unsigned int getFrameBackColor() const;
		void setFrameBackColor(unsigned int value);

		unsigned int getFrameBackColor2() const;
		void setFrameBackColor2(unsigned int value);

		tkLinearGradientMode *getFrameGradientMode() const;
		void setFrameGradientMode(tkLinearGradientMode *value);

		unsigned int getFrameOutlineColor() const;
		void setFrameOutlineColor(unsigned int value);

		tkDashStyle *getFrameOutlineStyle() const;
		void setFrameOutlineStyle(tkDashStyle *value);

		int getFrameOutlineWidth() const;
		void setFrameOutlineWidth(int value);

		int getFramePaddingX() const;
		void setFramePaddingX(int value);

		int getFramePaddingY() const;
		void setFramePaddingY(int value);

		int getFrameTransparency() const;
		void setFrameTransparency(int value);

		tkLabelFrameType *getFrameType() const;
		void setFrameType(tkLabelFrameType *value);

		bool getFrameVisible() const;
		void setFrameVisible(bool value);

		unsigned int getHaloColor() const;
		void setHaloColor(unsigned int value);

		int getHaloSize() const;
		void setHaloSize(int value);

		bool getHaloVisible() const;
		void setHaloVisible(bool value);

		tkLabelAlignment *getInboxAlignment() const;
		void setInboxAlignment(tkLabelAlignment *value);

		tkLineLabelOrientation *getLineOrientation() const;
		void setLineOrientation(tkLineLabelOrientation *value);

		dynamic *getMaxValue() const;
		void setMaxValue(dynamic *value);

		dynamic *getMinValue() const;
		void setMinValue(dynamic *value);

		std::wstring getName() const;
		void setName(const std::wstring &value);

		double getOffsetX() const;
		void setOffsetX(double value);

		double getOffsetY() const;
		void setOffsetY(double value);

		int getPriority() const;
		void setPriority(int value);

		std::wstring Serialize();

		unsigned int getShadowColor() const;
		void setShadowColor(unsigned int value);

		int getShadowOffsetX() const;
		void setShadowOffsetX(int value);

		int getShadowOffsetY() const;
		void setShadowOffsetY(int value);

		bool getShadowVisible() const;
		void setShadowVisible(bool value);

		bool getVisible() const;
		void setVisible(bool value);
	};
}
