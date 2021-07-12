#include "LabelStyle.h"

namespace LegendControl
{
	using namespace MapWinGIS;

	LabelStyle::LabelStyle(LabelCategory *cat)
	{
		std::vector<PropertyInfo*> props = cat->GetType()->GetProperties();
		for (auto prop : props)
		{
			PropertyInfo *propDest = this->GetType()->GetProperty(prop->Name);
			propDest->SetValue(this, prop->GetValue(cat, nullptr), nullptr);
		}
	}

	Size LabelStyle::MeasureString(Graphics *g, const std::wstring &s, int maxFontSize)
	{
		int fontSize = this->getFontSize();
		if (maxFontSize > 0 && maxFontSize < fontSize)
		{
			fontSize = maxFontSize;
		}

		// font options
		FontStyle style = FontStyle::Regular;
		if (this->getFontUnderline())
		{
			style |= FontStyle::Underline;
		}

		if (this->getFontBold())
		{
			style |= FontStyle::Bold;
		}

		if (this->getFontItalic())
		{
			style |= FontStyle::Italic;
		}

		if (this->getFontStrikeOut())
		{
			style |= FontStyle::Strikeout;
		}

		Font *font = new Font(this->getFontName(), fontSize, style);
		StringFormat *format = this->StringFormatByAlignment(this->getInboxAlignment());

		SizeF sizef = g->MeasureString(s, font);
		Size size = Size(static_cast<int>(sizef.Width), static_cast<int>(sizef.Height));
		size.Width += 1;
		size.Height += 1;

		if (this->getFrameVisible())
		{
			size.Width += this->getFramePaddingX();
			size.Height += this->getFramePaddingY();
		}

		return size;
	}

	Color LabelStyle::GetColor(unsigned int color, int alpha)
	{
		if (alpha != 255)
		{
			return Color::FromArgb(alpha, ColorTranslator::FromOle(static_cast<int>(color)));
		}
		else
		{
			return ColorTranslator::FromOle(static_cast<int>(color));
		}
	}

	Rectangle LabelStyle::Draw(Graphics *g, System::Drawing::Point pntOrigin, const std::wstring &s, bool useAlignment, int maxFontSize)
	{
		int fontSize = this->getFontSize();
		if (maxFontSize > 0 && maxFontSize < fontSize)
		{
			fontSize = maxFontSize;
		}

		// font options
		FontStyle style = FontStyle::Regular;
		if (this->getFontUnderline())
		{
			style |= FontStyle::Underline;
		}

		if (this->getFontBold())
		{
			style |= FontStyle::Bold;
		}

		if (this->getFontItalic())
		{
			style |= FontStyle::Italic;
		}

		if (this->getFontStrikeOut())
		{
			style |= FontStyle::Strikeout;
		}

		Font *font = new Font(this->getFontName(), fontSize, style);
		StringFormat *format = this->StringFormatByAlignment(this->getInboxAlignment());

		SizeF sizef = g->MeasureString(s, font);
		Size size = Size(static_cast<int>(sizef.Width), static_cast<int>(sizef.Height));
		Rectangle rect = Rectangle(pntOrigin, size);
		rect.Height += 1; // to avoid clipping he letters in some cases
		rect.Width += 1;

		if (useAlignment)
		{
			this->AlignRectangle(rect, this->getAlignment());

			// offset
			rect.X += static_cast<int>(this->getOffsetX());
			rect.Y += static_cast<int>(this->getOffsetY());
		}

		if (this->getFrameVisible())
		{
			rect.Width += this->getFramePaddingX();
			rect.Height += this->getFramePaddingY();
		}

		// drawing a frame
		if ((this->getFrameTransparency() != 0) && this->getFrameVisible())
		{
			g->InterpolationMode = InterpolationMode::NearestNeighbor;
			g->SmoothingMode = SmoothingMode::None;
			Pen *penFrame = new Pen(this->GetColor(this->getFrameOutlineColor(), this->getFrameTransparency()), this->getFrameOutlineWidth()); // Colors.IntegerToColor(base.FrameOutlineColor));
			penFrame->DashStyle = static_cast<DashStyle>(this->getFrameOutlineStyle());
			if (this->getFrameGradientMode() != MapWinGIS::tkLinearGradientMode::gmNone)
			{
				LinearGradientBrush *lgb = new LinearGradientBrush(rect, this->GetColor(this->getFrameBackColor(), this->getFrameTransparency()), this->GetColor(this->getFrameBackColor2(), this->getFrameTransparency()), static_cast<LinearGradientMode>(this->getFrameGradientMode()));
				this->DrawLabelFrame(g, lgb, penFrame, rect);
				delete lgb;
			}
			else
			{
				SolidBrush *brush = new SolidBrush(this->GetColor(this->getFrameBackColor(), this->getFrameTransparency()));
				this->DrawLabelFrame(g, brush, penFrame, rect);
				delete brush;
			}

			delete penFrame;
			g->InterpolationMode = InterpolationMode::HighQualityBicubic;
			g->SmoothingMode = SmoothingMode::HighQuality;
		}

		// drawing the label itself
		if (this->getFontTransparency() != 0)
		{
			GraphicsPath *path = new GraphicsPath();
			path->StartFigure();
			path->AddString(s, font->FontFamily, static_cast<int>(font->Style), static_cast<float>(fontSize) * 96.0f / 72.0f, rect, format);
			path->CloseFigure();

			// shadow
			if (this->getShadowVisible())
			{
				SolidBrush *brushShadow = new SolidBrush(this->GetColor(this->getShadowColor(), this->getFontTransparency()));
				Matrix *mtx = new Matrix();
				mtx->Translate(this->getShadowOffsetX(), this->getShadowOffsetY());
				path->Transform(mtx);
				g->FillPath(brushShadow, path);
				mtx->Translate(-2 * this->getShadowOffsetX(), -2 * this->getShadowOffsetY());
				path->Transform(mtx);
				delete mtx;
			}

			// halo
			if (this->getHaloVisible())
			{
				float width = static_cast<float>(font->Size) / 16.0f * static_cast<float>(this->getHaloSize());
				Pen *penHalo = new Pen(this->GetColor(this->getHaloColor(), this->getFontTransparency()), width);
				penHalo->LineJoin = LineJoin::Round;
				g->DrawPath(penHalo, path);
				delete penHalo;
			}

			// font outline
			if (this->getFontOutlineVisible())
			{
				Pen *penOutline = new Pen(this->GetColor(this->getFontOutlineColor(), this->getFontTransparency()), this->getFontOutlineWidth());
				penOutline->LineJoin = LineJoin::Round;
				g->DrawPath(penOutline, path);
				delete penOutline;
			}

			// the font itself
			if (this->getFontGradientMode() != MapWinGIS::tkLinearGradientMode::gmNone)
			{
				LinearGradientBrush *lgb = new LinearGradientBrush(rect, this->GetColor(this->getFontColor(), this->getFontTransparency()), this->GetColor(this->getFontColor2(), this->getFontTransparency()), static_cast<LinearGradientMode>(this->getFontGradientMode()));
				g->FillPath(lgb, path);
				delete lgb;
			}
			else
			{
				SolidBrush *brush = new SolidBrush(this->GetColor(this->getFontColor(), this->getFontTransparency()));
				g->FillPath(brush, path);
				delete brush;
			}

			delete path;
		} // (fontTransparency != 0)

		return rect;
	}

	StringFormat *LabelStyle::StringFormatByAlignment(MapWinGIS::tkLabelAlignment *alignment)
	{
		StringFormat *fmt = new StringFormat();
		switch (alignment)
		{
			case MapWinGIS::tkLabelAlignment::laCenter:
				fmt->Alignment = StringAlignment::Center;
				fmt->LineAlignment = StringAlignment::Center;
				break;
			case MapWinGIS::tkLabelAlignment::laCenterLeft:
				fmt->Alignment = StringAlignment::Near;
				fmt->LineAlignment = StringAlignment::Center;
				break;
			case MapWinGIS::tkLabelAlignment::laCenterRight:
				fmt->Alignment = StringAlignment::Far;
				fmt->LineAlignment = StringAlignment::Center;
				break;
			case MapWinGIS::tkLabelAlignment::laBottomCenter:
				fmt->Alignment = StringAlignment::Center;
				fmt->LineAlignment = StringAlignment::Far;
				break;
			case MapWinGIS::tkLabelAlignment::laBottomLeft:
				fmt->Alignment = StringAlignment::Near;
				fmt->LineAlignment = StringAlignment::Far;
				break;
			case MapWinGIS::tkLabelAlignment::laBottomRight:
				fmt->Alignment = StringAlignment::Far;
				fmt->LineAlignment = StringAlignment::Far;
				break;
			case MapWinGIS::tkLabelAlignment::laTopCenter:
				fmt->Alignment = StringAlignment::Center;
				fmt->LineAlignment = StringAlignment::Near;
				break;
			case MapWinGIS::tkLabelAlignment::laTopLeft:
				fmt->Alignment = StringAlignment::Near;
				fmt->LineAlignment = StringAlignment::Near;
				break;
			case MapWinGIS::tkLabelAlignment::laTopRight:
				fmt->Alignment = StringAlignment::Far;
				fmt->LineAlignment = StringAlignment::Near;
				break;
		}

		return fmt;
	}

	void LabelStyle::AlignRectangle(Rectangle &r, tkLabelAlignment *alignment)
	{
		switch (alignment)
		{
			case tkLabelAlignment::laTopLeft:
							r.X -= r.Width;
							r.Y -= r.Height;
							break;
			case tkLabelAlignment::laTopCenter:
							r.X -= r.Width / 2;
							r.Y -= r.Height;
							break;
			case tkLabelAlignment::laTopRight:
							r.X += 0;
							r.Y -= r.Height;
							break;
			case tkLabelAlignment::laCenterLeft:
							r.X -= r.Width;
							r.Y -= r.Height / 2;
							break;
			case tkLabelAlignment::laCenter:
							r.X -= r.Width / 2;
							r.Y -= r.Height / 2;
							break;
			case tkLabelAlignment::laCenterRight:
							r.X += 0;
							r.Y -= r.Height / 2;
							break;
			case tkLabelAlignment::laBottomLeft:
							r.X -= r.Width;
							r.Y += 0;
							break;
			case tkLabelAlignment::laBottomCenter:
							r.X -= r.Width / 2;
							r.Y += 0;
							break;
			case tkLabelAlignment::laBottomRight:
							// rect.MoveToXY(0, 0);
							break;
		}
		return;
	}

	void LabelStyle::DrawLabelFrame(Graphics *g, Brush *brush, Pen *pen, Rectangle rect)
	{
		switch (this->getFrameType())
		{
			case tkLabelFrameType::lfRectangle:
			{
					g->FillRectangle(brush, rect);
					g->DrawRectangle(pen, rect);
					break;
			}

			case tkLabelFrameType::lfRoundedRectangle:
			{
					int left = rect.X;
					int right = rect.X + rect.Width;
					int top = rect.Y;
					int bottom = rect.Y + rect.Height;

					GraphicsPath *path = new GraphicsPath();
					path->StartFigure();

					path->AddLine(left + rect.Height, top, right - rect.Height, top);
					path->AddArc(right - rect.Height, top, rect.Height, rect.Height, -90.0f, 180.0f);
					path->AddLine(right - rect.Height, bottom, left + rect.Height, bottom);
					path->AddArc(left, top, rect.Height, rect.Height, 90.0f, 180.0f);
					path->CloseFigure();
					g->FillPath(brush, path);
					g->DrawPath(pen, path);
					delete path;
					break;
			}

			case tkLabelFrameType::lfPointedRectangle:
			{
					float left = rect.X;
					float right = rect.X + rect.Width;
					float top = rect.Y;
					float bottom = rect.Y + rect.Height;

					GraphicsPath *path = new GraphicsPath();
					path->StartFigure();
					path->AddLine(left + (rect.Height / 4), top, right - (rect.Height / 4), top);

					path->AddLine(right - (rect.Height / 4), top, right, (top + bottom) / 2);
					path->AddLine(right, (top + bottom) / 2, right - (rect.Height / 4), bottom);

					path->AddLine(right - (rect.Height / 4), bottom, left + (rect.Height / 4), bottom);

					path->AddLine(left + (rect.Height / 4), bottom, left, (top + bottom) / 2);
					path->AddLine(left, (top + bottom) / 2, left + (rect.Height / 4), top);

					path->CloseFigure();
					g->FillPath(brush, path);
					g->DrawPath(pen, path);
					delete path;
					break;
			}
		}
	}

	tkLabelAlignment *LabelStyle::getAlignment() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setAlignment(tkLabelAlignment *value)
	{
		throw NotImplementedException();
	}

	void LabelStyle::Deserialize(const std::wstring &newVal)
	{
		throw NotImplementedException();
	}

	bool LabelStyle::getEnabled() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setEnabled(bool value)
	{
		throw NotImplementedException();
	}

	std::wstring LabelStyle::getExpression() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setExpression(const std::wstring &value)
	{
		throw NotImplementedException();
	}

	bool LabelStyle::getFontBold() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setFontBold(bool value)
	{
		throw NotImplementedException();
	}

	unsigned int LabelStyle::getFontColor() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setFontColor(unsigned int value)
	{
		throw NotImplementedException();
	}

	unsigned int LabelStyle::getFontColor2() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setFontColor2(unsigned int value)
	{
		throw NotImplementedException();
	}

	tkLinearGradientMode *LabelStyle::getFontGradientMode() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setFontGradientMode(tkLinearGradientMode *value)
	{
		throw NotImplementedException();
	}

	bool LabelStyle::getFontItalic() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setFontItalic(bool value)
	{
		throw NotImplementedException();
	}

	std::wstring LabelStyle::getFontName() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setFontName(const std::wstring &value)
	{
		throw NotImplementedException();
	}

	unsigned int LabelStyle::getFontOutlineColor() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setFontOutlineColor(unsigned int value)
	{
		throw NotImplementedException();
	}

	bool LabelStyle::getFontOutlineVisible() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setFontOutlineVisible(bool value)
	{
		throw NotImplementedException();
	}

	int LabelStyle::getFontOutlineWidth() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setFontOutlineWidth(int value)
	{
		throw NotImplementedException();
	}

	int LabelStyle::getFontSize() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setFontSize(int value)
	{
		throw NotImplementedException();
	}

	bool LabelStyle::getFontStrikeOut() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setFontStrikeOut(bool value)
	{
		throw NotImplementedException();
	}

	int LabelStyle::getFontTransparency() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setFontTransparency(int value)
	{
		throw NotImplementedException();
	}

	bool LabelStyle::getFontUnderline() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setFontUnderline(bool value)
	{
		throw NotImplementedException();
	}

	unsigned int LabelStyle::getFrameBackColor() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setFrameBackColor(unsigned int value)
	{
		throw NotImplementedException();
	}

	unsigned int LabelStyle::getFrameBackColor2() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setFrameBackColor2(unsigned int value)
	{
		throw NotImplementedException();
	}

	tkLinearGradientMode *LabelStyle::getFrameGradientMode() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setFrameGradientMode(tkLinearGradientMode *value)
	{
		throw NotImplementedException();
	}

	unsigned int LabelStyle::getFrameOutlineColor() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setFrameOutlineColor(unsigned int value)
	{
		throw NotImplementedException();
	}

	tkDashStyle *LabelStyle::getFrameOutlineStyle() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setFrameOutlineStyle(tkDashStyle *value)
	{
		throw NotImplementedException();
	}

	int LabelStyle::getFrameOutlineWidth() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setFrameOutlineWidth(int value)
	{
		throw NotImplementedException();
	}

	int LabelStyle::getFramePaddingX() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setFramePaddingX(int value)
	{
		throw NotImplementedException();
	}

	int LabelStyle::getFramePaddingY() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setFramePaddingY(int value)
	{
		throw NotImplementedException();
	}

	int LabelStyle::getFrameTransparency() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setFrameTransparency(int value)
	{
		throw NotImplementedException();
	}

	tkLabelFrameType *LabelStyle::getFrameType() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setFrameType(tkLabelFrameType *value)
	{
		throw NotImplementedException();
	}

	bool LabelStyle::getFrameVisible() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setFrameVisible(bool value)
	{
		throw NotImplementedException();
	}

	unsigned int LabelStyle::getHaloColor() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setHaloColor(unsigned int value)
	{
		throw NotImplementedException();
	}

	int LabelStyle::getHaloSize() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setHaloSize(int value)
	{
		throw NotImplementedException();
	}

	bool LabelStyle::getHaloVisible() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setHaloVisible(bool value)
	{
		throw NotImplementedException();
	}

	tkLabelAlignment *LabelStyle::getInboxAlignment() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setInboxAlignment(tkLabelAlignment *value)
	{
		throw NotImplementedException();
	}

	tkLineLabelOrientation *LabelStyle::getLineOrientation() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setLineOrientation(tkLineLabelOrientation *value)
	{
		throw NotImplementedException();
	}

	dynamic *LabelStyle::getMaxValue() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setMaxValue(dynamic *value)
	{
		throw NotImplementedException();
	}

	dynamic *LabelStyle::getMinValue() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setMinValue(dynamic *value)
	{
		throw NotImplementedException();
	}

	std::wstring LabelStyle::getName() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setName(const std::wstring &value)
	{
		throw NotImplementedException();
	}

	double LabelStyle::getOffsetX() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setOffsetX(double value)
	{
		throw NotImplementedException();
	}

	double LabelStyle::getOffsetY() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setOffsetY(double value)
	{
		throw NotImplementedException();
	}

	int LabelStyle::getPriority() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setPriority(int value)
	{
		throw NotImplementedException();
	}

	std::wstring LabelStyle::Serialize()
	{
		throw NotImplementedException();
	}

	unsigned int LabelStyle::getShadowColor() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setShadowColor(unsigned int value)
	{
		throw NotImplementedException();
	}

	int LabelStyle::getShadowOffsetX() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setShadowOffsetX(int value)
	{
		throw NotImplementedException();
	}

	int LabelStyle::getShadowOffsetY() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setShadowOffsetY(int value)
	{
		throw NotImplementedException();
	}

	bool LabelStyle::getShadowVisible() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setShadowVisible(bool value)
	{
		throw NotImplementedException();
	}

	bool LabelStyle::getVisible() const
	{
		throw NotImplementedException();
	}

	void LabelStyle::setVisible(bool value)
	{
		throw NotImplementedException();
	}
}
