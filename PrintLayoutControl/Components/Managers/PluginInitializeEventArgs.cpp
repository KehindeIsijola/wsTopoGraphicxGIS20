#include "PluginInitializeEventArgs.h"
#include "../IBasicMap.h"
#include "../PreviewMap/IPreviewMap.h"
#include "../Legend/ILegend.h"
#include "../TopoGraphicxGIS.Components.mwStatusStrip.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Components;
using namespace System::Collections;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		ILegend ^PluginInitializeEventArgs::Legend::get()
		{
			return _legend;
		}

		void PluginInitializeEventArgs::Legend::set(ILegend ^value)
		{
			_legend = value;
		}

		IBasicMap ^PluginInitializeEventArgs::Map::get()
		{
			return _map;
		}

		void PluginInitializeEventArgs::Map::set(IBasicMap ^value)
		{
			_map = value;
		}

		MenuStrip ^PluginInitializeEventArgs::MenuStrip::get()
		{
			return _menuStrip;
		}

		void PluginInitializeEventArgs::MenuStrip::set(MenuStrip ^value)
		{
			_menuStrip = value;
		}

		PreviewMap::IPreviewMap ^PluginInitializeEventArgs::PreviewMap::get()
		{
			return _previewMap;
		}

		void PluginInitializeEventArgs::PreviewMap::set(PreviewMap::IPreviewMap ^value)
		{
			_previewMap = value;
		}

		bool PluginInitializeEventArgs::PluginMenuIsVisible::get()
		{
			return _pluginMenuIsVisible;
		}

		void PluginInitializeEventArgs::PluginMenuIsVisible::set(bool value)
		{
			_pluginMenuIsVisible = value;
		}

		mwStatusStrip ^PluginInitializeEventArgs::StatusBar::get()
		{
			return _mwStatusStrip;
		}

		void PluginInitializeEventArgs::StatusBar::set(mwStatusStrip ^value)
		{
			_mwStatusStrip = value;
		}

		ToolStripContainer ^PluginInitializeEventArgs::ToolStripContainer::get()
		{
			return _toolStripContainer;
		}

		void PluginInitializeEventArgs::ToolStripContainer::set(ToolStripContainer ^value)
		{
			_toolStripContainer = value;
		}
	}
}
