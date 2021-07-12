#include "Layer.h"
#include "globals.h"
#include "LegendObjects.h"
#include "LabelStyle.h"

namespace LegendControl
{
	using namespace MapWindow::Interfaces;
	using namespace MapWinGIS;

	Layer::Layer(Legend *leg) : m_Legend(leg)
	{
		// The next line MUST GO FIRST in the constructor

		// The previous line MUST GO FIRST in the constructor
		this->setExpanded(this->m_Legend->m_Map->ShapeDrawingMethod == MapWinGIS::tkShapeDrawingMethod::dmNewSymbology);

		// Expanded = false;
		this->ColorLegend = new ArrayList();
		this->m_Handle = -1;
		this->m_Icon = nullptr;
		this->setType(eLayerType::Invalid);
		this->m_UseDynamicVisibility = false;
		this->HasTransparency = false;

		this->Elements = std::vector<LayerElement*>();

		// _symbologySettings = new SymbologySettings();
		this->m_CustomObjects = new Hashtable();
		this->m_smallIconWasDrawn = false;

		// m_height = 0;
	}

//C# TO C++ CONVERTER WARNING: Unlike C#, there is no automatic call to this finalizer method in native C++:
	void Layer::Finalize()
	{
	}

	bool Layer::getExpanded() const
	{
		return this->m_Expanded;
	}

	void Layer::setExpanded(bool value)
	{
		this->m_Expanded = value;
		this->m_Legend->Redraw();
	}

	int Layer::getHandle() const
	{
		return this->m_Handle;
	}

	int Layer::getHeight() const
	{
		return this->CalcHeight();
	}

	bool Layer::getHideFromLegend() const
	{
		return privateHideFromLegend;
	}

	void Layer::setHideFromLegend(bool value)
	{
		privateHideFromLegend = value;
	}

	std::any Layer::getIcon() const
	{
		return this->m_Icon;
	}

	void Layer::setIcon(const std::any &value)
	{
		if (globals::IsSupportedPicture(value))
		{
			this->m_Icon = value;
		}
		else
		{
			throw std::runtime_error("Legend Error: Invalid Group Icon type");
		}
	}

	double Layer::getMaxVisibleScale() const
	{
		return this->m_Legend->m_Map.get_LayerMaxVisibleScale(this->m_Handle);
	}

	void Layer::setMaxVisibleScale(double value)
	{
		this->m_Legend->m_Map.set_LayerMaxVisibleScale(this->m_Handle, value);
	}

	double Layer::getMinVisibleScale() const
	{
		return this->m_Legend->m_Map.get_LayerMinVisibleScale(this->m_Handle);
	}

	void Layer::setMinVisibleScale(double value)
	{
		this->m_Legend->m_Map.set_LayerMinVisibleScale(this->m_Handle, value);
	}

	bool Layer::getSkipOverDuringSave() const
	{
		return this->m_Legend->m_Map.get_LayerSkipOnSaving(this->getHandle());

		// return m_SkipDuringSave;
	}

	void Layer::setSkipOverDuringSave(bool value)
	{
		this->m_Legend->m_Map.set_LayerSkipOnSaving(this->getHandle(), value);

		// m_SkipDuringSave = value;
	}

	eLayerType Layer::getType() const
	{
		return privateType;
	}

	void Layer::setType(eLayerType value)
	{
		privateType = value;
	}

	bool Layer::getUseDynamicVisibility() const
	{
		if (this->m_Legend->m_Map.ShapeDrawingMethod != tkShapeDrawingMethod::dmNewSymbology)
		{
			return this->m_UseDynamicVisibility;
		}

		return this->m_Legend->m_Map.get_LayerDynamicVisibility(this->getHandle());
	}

	void Layer::setUseDynamicVisibility(bool value)
	{
		if (this->m_Legend->m_Map.ShapeDrawingMethod != tkShapeDrawingMethod::dmNewSymbology)
		{
			this->m_UseDynamicVisibility = value;
		}
		else
		{
			this->m_Legend->m_Map.set_LayerDynamicVisibility(this->getHandle(), value);
		}
	}

	bool Layer::getVisible() const
	{
		return this->m_Legend->m_Map.get_LayerVisible(this->m_Handle);
	}

	void Layer::setVisible(bool value)
	{
		auto oldVal = this->m_Legend->m_Map.get_LayerVisible(this->m_Handle);
		if (oldVal != value)
		{
			this->m_Legend->m_Map.set_LayerVisible(this->m_Handle, value);
			this->m_Legend->Redraw();
		}
	}

	void Layer::setNewColorLegend(const std::any &value)
	{
		auto ColorScheme = value;

		this->ColorLegend->Clear();

		Color startColor, endColor;
		std::wstring startVal, endVal;
		std::wstring Caption;
		int NumBreaks;
		ColorInfo ci;

		this->HasTransparency = this->m_Legend->HasTransparency(this->m_Legend->getMap()->get_GetObject(this->getHandle()));

		if (ColorScheme != nullptr)
		{
			auto sfcs = dynamic_cast<MapWinGIS::ShapefileColorScheme*>(ColorScheme);
			if (sfcs != nullptr)
			{
				ShapefileColorBreak *Break = nullptr;
				NumBreaks = sfcs->NumBreaks();
				for (auto i = 0; i < NumBreaks; i++)
				{
					// get the break
					Break = sfcs->get_ColorBreak(i);

					// get the start and end colors
					startColor = globals::UintToColor(Break->StartColor);
					endColor = globals::UintToColor(Break->EndColor);

					Caption = Break->Caption;
					if (Caption.length() < 1)
					{
						// get the values for the caption
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
						startVal = Break->StartValue.ToString();

//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
						endVal = Break->EndValue.ToString();

						if (startVal.compare(endVal) == 0)
						{
							Caption = startVal;
						}
						else
						{
							Caption = startVal + L" - " + endVal;
						}
					}

					// add to the list
					ci = ColorInfo(startColor, endColor, Caption);

					this->ColorLegend->Add(ci);
				}
			}
			else
			{
				auto gcs = dynamic_cast<MapWinGIS::GridColorScheme*>(ColorScheme);
				if (gcs != nullptr)
				{
					GridColorBreak *gcBreak;
					NumBreaks = gcs->NumBreaks;
					for (auto i = 0; i < NumBreaks; i++)
					{
						// get the break
						gcBreak = gcs->get_Break(i);

						// get the start and end colors
						startColor = globals::UintToColor(gcBreak->LowColor);
						endColor = globals::UintToColor(gcBreak->HighColor);

						Caption = gcBreak->Caption;
						if (Caption.length() < 1)
						{
							// get the values for the caption
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
							startVal = std::round(gcBreak->LowValue * std::pow(10, 3)) / std::pow(10, 3).ToString();
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
							endVal = std::round(gcBreak->HighValue * std::pow(10, 3)) / std::pow(10, 3).ToString();
							Caption = startVal + L" - " + endVal; // generate a caption
						}

						// add to the list
						ci = ColorInfo(startColor, endColor, Caption);
						this->ColorLegend->Add(ci);
					}

					// now add the NoDataColor information
					ci = ColorInfo(globals::UintToColor(gcs->NoDataColor), globals::UintToColor(gcs->NoDataColor), L"No Data", this->HasTransparency);
					this->ColorLegend->Add(ci);
				}
			}
		}
	}

	std::any Layer::GetCustomObject(const std::wstring &key)
	{
		return this->m_CustomObjects[key];
	}

	void Layer::Refresh()
	{
		this->setNewColorLegend(this->m_Legend->m_Map.GetColorScheme(this->getHandle()));
		this->m_Legend->Redraw();
	}

	void Layer::SetCustomObject(std::any obj, const std::wstring &key)
	{
		this->m_CustomObjects[key] = obj;
	}

	Bitmap *Layer::Snapshot()
	{
		return this->m_Legend->LayerSnapshot(this->getHandle());
	}

	Bitmap *Layer::Snapshot(int imgWidth)
	{
		return this->m_Legend->LayerSnapshot(this->getHandle(), imgWidth);
	}

	int Layer::get_CategoryHeight(ShapeDrawingOptions *options)
	{
		if (this->getType() == eLayerType::PolygonShapefile || this->getType() == eLayerType::LineShapefile)
		{
			return Constants::CS_ITEM_HEIGHT + 2;
		}
		else if (this->getType() == eLayerType::PointShapefile && options->Picture != nullptr && options->PointType == MapWinGIS::tkPointSymbolType::ptSymbolPicture)
		{
			if (options->Picture->Height * options->PictureScaleY + 2 <= Constants::CS_ITEM_HEIGHT)
			{
				return Constants::CS_ITEM_HEIGHT + 2;
			}
			else
			{
				return static_cast<int>(options->Picture->Height * options->PictureScaleY + 2);
			}
		}
		else if (this->getType() == eLayerType::PointShapefile)
		{
			if (options->PointSize + 2 <= Constants::CS_ITEM_HEIGHT)
			{
				return Constants::CS_ITEM_HEIGHT + 2;
			}
			else
			{
				return static_cast<int>(options->PointSize) + 2;
			}
		}
		else
		{
			return 0;
		}
	}

	int Layer::get_CategoryWidth(ShapeDrawingOptions *options)
	{
		auto maxWidth = 100;
		if (this->getType() == eLayerType::PolygonShapefile || this->getType() == eLayerType::LineShapefile)
		{
			return Constants::ICON_WIDTH;
		}
		else if (this->getType() == eLayerType::PointShapefile && options->Picture != nullptr && options->PointType == MapWinGIS::tkPointSymbolType::ptSymbolPicture)
		{
			if (options->Picture->Width * options->PictureScaleX <= Constants::ICON_WIDTH)
			{
				return Constants::ICON_WIDTH;
			}
			else
			{
				auto width = static_cast<int>(options->Picture->Width * options->PictureScaleX);
				if (width <= maxWidth)
				{
					return width;
				}
				else
				{
					return maxWidth;
				}
			}
		}
		else if (this->getType() == eLayerType::PointShapefile)
		{
			if (options->PointSize <= Constants::ICON_WIDTH)
			{
				return Constants::ICON_WIDTH;
			}
			else
			{
				auto width = static_cast<int>(options->PointSize);
				if (width <= maxWidth)
				{
					return width;
				}
				else
				{
					return maxWidth;
				}
			}
		}
		else
		{
			return 0;
		}
	}

	int Layer::get_MaxIconWidth(Shapefile *sf)
	{
		if (sf == nullptr)
		{
			return 0;
		}

		auto maxWidth = this->get_CategoryWidth(sf->DefaultDrawingOptions);
		for (auto i = 0; i < sf->Categories->Count; i++)
		{
			auto width = this->get_CategoryWidth(sf->Categories->get_Item(i).DrawingOptions);
			if (width > maxWidth)
			{
				maxWidth = width;
			}
		}

		return maxWidth;
	}

	int Layer::CalcHeight(bool UseExpandedHeight)
	{
		// to affect drawing of the expansion box externally
		if (this->m_Expanded && this->ExpansionBoxCustomHeightFunction != nullptr)
		{
			auto ht = Constants::ITEM_HEIGHT;
			auto Handled = false;
			this->ExpansionBoxCustomHeightFunction(this->m_Handle, this->m_Legend->getWidth(), ht, Handled);
			if (Handled)
			{
				return ht + Constants::ITEM_HEIGHT + Constants::EXPAND_BOX_TOP_PAD * 2;
			}
			else
			{
				return Constants::ITEM_HEIGHT;
			}
		}

		auto ret = 0;

		if (this->m_Legend->m_Map.ShapeDrawingMethod != MapWinGIS::tkShapeDrawingMethod::dmNewSymbology || (this->getType() == eLayerType::Grid || this->getType() == eLayerType::Image || this->getType() == eLayerType::Tiles))
		{
			// Our own calculation
			if (UseExpandedHeight == false && (this->m_Expanded == false || this->ColorLegend->Count == 0))
			{
				// || (this.Type == eLayerType.Image))
				ret = Constants::ITEM_HEIGHT;
			}
			else
			{
				ret = Constants::ITEM_HEIGHT + (this->ColorLegend->Count * Constants::CS_ITEM_HEIGHT) + 2;
			}

			// Add in caption space
			if (UseExpandedHeight || this->m_Expanded)
			{
				ret += (StringHelper::trim(this->ColorSchemeFieldCaption) != L"" ? Constants::CS_ITEM_HEIGHT : 0) + (StringHelper::trim(this->StippleSchemeFieldCaption) != L"" ? Constants::CS_ITEM_HEIGHT : 0);
			}

			// Add in extra for hatching
			if ((UseExpandedHeight || this->m_Expanded) && (this->HatchingScheme != nullptr && this->HatchingScheme->NumHatches() > 0))
			{
				ret += this->HatchingScheme->NumHatches() * Constants::CS_ITEM_HEIGHT;
			}

			// Add in extra for point image scheme (5/2/2010 DK)
			if ((UseExpandedHeight || this->m_Expanded) && (this->PointImageScheme != nullptr && this->PointImageScheme->getNumberItems() > 0))
			{
				if (this->PointImageFieldCaption == L"")
				{
					ret += (this->PointImageScheme->getItems()->Count * Constants::CS_ITEM_HEIGHT) + 2;
				}
				else
				{
					ret += ((this->PointImageScheme->getItems()->Count + 1) * Constants::CS_ITEM_HEIGHT) + 2;
				}
			}
		}

			// --------------------------------------------------------
			// new drawing procedure
			// --------------------------------------------------------
		else if (this->m_Legend->m_Map->ShapeDrawingMethod == MapWinGIS::tkShapeDrawingMethod::dmNewSymbology)
		{
			auto sf = dynamic_cast<MapWinGIS::Shapefile*>(this->m_Legend->m_Map.get_GetObject(this->getHandle()));

			if (UseExpandedHeight || this->m_Expanded)
			{
				ret = Constants::ITEM_HEIGHT + 2; // layer name

				// height of symbology or label
				int val1, val2;
				val1 = (this->get_CategoryHeight(sf->DefaultDrawingOptions) + 2); // default symbology

				if (sf->Labels->Count == 0 || sf->Labels->Visible == false || true)
				{
					// labels aren't drawn currently
					ret += val1;
				}
				else
				{
					// label preview is present
					auto style = new LabelStyle(sf->Labels.Options);
					auto img = new Bitmap(500, 200);
					auto g = Graphics::FromImage(img);
					auto size = style->MeasureString(g, L"String", 30);
					val2 = size.Height + 2;
					ret += val1 > val2 ? val1 : val2;
				}

				if (sf->Categories->Count > 0)
				{
					ret += Constants::CS_ITEM_HEIGHT + 2; // caption

					auto categories = sf->Categories;
					if (this->getType() == eLayerType::LineShapefile || this->getType() == eLayerType::PolygonShapefile)
					{
						ret += sf->Categories->Count * (Constants::CS_ITEM_HEIGHT + 2);
					}
					else
					{
						for (auto i = 0; i < sf->Categories->Count; i++)
						{
							ret += this->get_CategoryHeight(categories->get_Item(i).DrawingOptions);
						}
					}

					ret += 2;
				}

				if (sf->Charts->Count > 0 && sf->Charts.NumFields > 0 && sf->Charts->Visible)
				{
					ret += (Constants::CS_ITEM_HEIGHT + 2); // caption
					ret += sf->Charts.IconHeight;
					ret += 2;

					ret += (sf->Charts.NumFields * (Constants::CS_ITEM_HEIGHT + 2));
				}
			}
			else
			{
				ret = Constants::ITEM_HEIGHT;
			}

			// TODO: Add caption space
			// if (UseExpandedHeight || m_Expanded)
			// ret += (ColorSchemeFieldCaption.Trim() != "" ? Constants.CS_ITEM_HEIGHT : 0) + (StippleSchemeFieldCaption.Trim() != "" ? Constants.CS_ITEM_HEIGHT : 0);
		}

		this->m_height = ret; // cahching height here to get ri of recalculation when there are lots of categories

		return ret;
	}

	int Layer::CalcHeight()
	{
		return this->CalcHeight(this->getExpanded());
	}
}
