#include "Group.h"
#include "Legend.h"
#include "globals.h"
#include "Layer.h"
#include "Interfaces.h"


namespace LegendControl
{

	Group::Group(Legend *leg)
	{
		//The next line MUST GO FIRST in the constructor
		m_Legend = leg;
		//The previous line MUST GO FIRST in the constructor

		Layers = new ArrayList();
		setExpanded(true);
		setVisibleState(VisibleStateEnum::vsALL_VISIBLE);
		m_Handle = -1;
		setIcon(nullptr);
		m_StateLocked = false;
	}

//C# TO C++ CONVERTER WARNING: Unlike C#, there is no automatic call to this finalizer method in native C++:
	void Group::Finalize()
	{
		m_Legend = nullptr;
		Layers->Clear();
		Layers = nullptr;
		m_Icon = nullptr;
	}

	std::wstring Group::getText() const
	{
		return m_Caption;
	}

	void Group::setText(const std::wstring &value)
	{
		m_Caption = value;
		m_Legend->Redraw();
	}

	std::any Group::getIcon() const
	{
		return m_Icon;
	}

	void Group::setIcon(const std::any &value)
	{
		if (globals::IsSupportedPicture(value))
		{
			m_Icon = value;
			m_Legend->Redraw();
		}
		else
		{
			throw std::runtime_error("Legend Error: Invalid Group Icon type");
		}
	}

	int Group::getLayerCount() const
	{
		return Layers->Count;
	}

	Layer *Group::operator [](int LayerPosition)
	{
		if (LayerPosition >= 0 && LayerPosition < this->Layers->Count)
		{
			return std::any_cast<Layer*>(Layers[LayerPosition]);
		}

		globals::LastError = L"Invalid Layer Position within Group";
			return nullptr;
	}

	int Group::getHandle() const
	{
		return m_Handle;
	}

	Layer *Group::LayerByHandle(int Handle)
	{
		int count = Layers->Count;
		Layer *lyr = nullptr;
		for (int i = 0; i < count; i++)
		{
			lyr = std::any_cast<Layer*>(Layers[i]);
			if (lyr->getHandle() == Handle)
			{
				return lyr;
			}
		}
		return nullptr;
	}

	int Group::LayerPositionInGroup(int Handle)
	{
		int count = Layers->Count;
		Layer *lyr = nullptr;
		for (int i = 0; i < count; i++)
		{
			lyr = std::any_cast<Layer*>(Layers[i]);
			if (lyr->getHandle() == Handle)
			{
				return i;
			}
		}
		return -1;
	}

	int Group::LayerHandle(int PositionInGroup)
	{
		if (PositionInGroup >= 0 && PositionInGroup < Layers->Count)
		{
			return (std::any_cast<Layer*>(Layers[PositionInGroup]))->Handle;
		}

		globals::LastError = L"Invalid layer position within group";
		return -1;
	}

	bool Group::getExpanded() const
	{
		return m_Expanded;
	}

	void Group::setExpanded(bool value)
	{
		if (value != m_Expanded)
		{
			m_Expanded = value;
			RecalcHeight();
			m_Legend->Redraw();
		}
	}

	int Group::getHeight() const
	{
		RecalcHeight();
		return m_Height;
	}

	int Group::getExpandedHeight() const
	{
		int NumLayers = Layers->Count;
		//initialize the height to just the height of the group item
		int Retval = Constants::ITEM_HEIGHT;
		Layer *lyr;

		//now add all the heights of the Layers
		for (int i = 0; i < NumLayers; i++)
		{
			lyr = std::any_cast<Layer*>(Layers[i]);
			Retval += lyr->CalcHeight(true);
		}


		return Retval;
	}

	void Group::RecalcHeight()
	{
		int NumLayers = Layers->Count;
		//initialize the height to just the height of the group item
		m_Height = Constants::ITEM_HEIGHT;
		Layer *lyr;

		if (m_Expanded == true)
		{
			//now add all the heights of the Layers
			for (int i = 0; i < NumLayers; i++)
			{
				lyr = std::any_cast<Layer*>(Layers[i]);
				if (!lyr->getHideFromLegend())
				{
					m_Height += lyr->getHeight();
				}
			}
		}
		else
		{
			m_Height = Constants::ITEM_HEIGHT;
		}
	}

	bool Group::getLayersVisible() const
	{
		if (getVisibleState() == VisibleStateEnum::vsALL_HIDDEN)
		{
			return false;
		}
		else
		{
			return true;
		}
	}

	void Group::setLayersVisible(bool value)
	{
		if (value == true)
		{
			setVisibleState(VisibleStateEnum::vsALL_VISIBLE);
		}
		else
		{
			setVisibleState(VisibleStateEnum::vsALL_HIDDEN);
		}
	}

	VisibleStateEnum Group::getVisibleState() const
	{
		return m_VisibleState;
	}

	void Group::setVisibleState(VisibleStateEnum value)
	{
		if (value == VisibleStateEnum::vsPARTIAL_VISIBLE)
		{
			//not allowed
			throw std::runtime_error("Invalid [Property set] value: vsPARTIAL_VISIBLE");
		}

		m_VisibleState = value;
		UpdateLayerVisibility();
	}

	bool Group::getStateLocked() const
	{
		return m_StateLocked;
	}

	void Group::setStateLocked(bool value)
	{
		m_StateLocked = value;
	}

	void Group::UpdateLayerVisibility()
	{
		int NumLayers = Layers->Count;
		Layer *lyr = nullptr;
		bool visible = false;
		if (m_VisibleState == VisibleStateEnum::vsALL_VISIBLE)
		{
			visible = true;
		}

		for (int i = 0; i < NumLayers; i++)
		{
			lyr = std::any_cast<Layer*>(Layers[i]);
			bool oldState = m_Legend->m_Map.get_LayerVisible(lyr->getHandle());

			m_Legend->m_Map.set_LayerVisible(lyr->getHandle(),visible);

			if (oldState != visible)
			{
				bool cancel = false;
				m_Legend->FireLayerVisibleChanged(lyr->getHandle(),visible, cancel);
				if (cancel == true)
				{
					lyr->setVisible(!(visible));
				}
			}

	#if defined(OCX_VERSION49)
			if (lyr->getType() == MapWindow::Interfaces::eLayerType::Tiles)
			{
				m_Legend->m_Map.Tiles->Visible = visible;
			}
	#endif
		}
	}

	void Group::UpdateGroupVisibility()
	{
		int NumVisible = 0;
		int NumLayers = Layers->Count;
		Layer *lyr = nullptr;
		for (int i = 0; i < NumLayers; i++)
		{
			lyr = std::any_cast<Layer*>(Layers[i]);
			if (m_Legend->m_Map.get_LayerVisible(lyr->getHandle()) == true)
			{
				NumVisible++;
			}
		}

		if (NumVisible == NumLayers)
		{
			m_VisibleState = VisibleStateEnum::vsALL_VISIBLE;
		}
		else if (NumVisible == 0)
		{
			m_VisibleState = VisibleStateEnum::vsALL_HIDDEN;
		}
		else
		{
			m_VisibleState = VisibleStateEnum::vsPARTIAL_VISIBLE;
		}
	}

	System::Drawing::Bitmap *Group::Snapshot(int imgWidth)
	{

		Bitmap *bmp = nullptr; // = new Bitmap(imgWidth,imgHeight);
		Rectangle rect;

		System::Drawing::Graphics *g;

		bmp = new Bitmap(imgWidth,this->getExpandedHeight());
		g = Graphics::FromImage(bmp);
		g->Clear(System::Drawing::Color::White);

		rect = Rectangle(0,0,imgWidth,this->getExpandedHeight());

		m_Legend->DrawGroup(g,this,rect,true);

		return bmp;
	}
}
