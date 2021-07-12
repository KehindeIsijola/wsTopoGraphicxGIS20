using namespace System;

#include "TopoGraphicxGIS.Components.PluginManager.h"
#include "../IBasicMap.h"
#include "../Legend/ILegend.h"
#include "../TopoGraphicxGIS.Components.mwStatusStrip.h"

using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		PluginManager::PluginManager()
		{

		}

		ILegend ^PluginManager::Legend::get()
		{
			return _legend;
		}

		void PluginManager::Legend::set(ILegend ^value)
		{
			_legend = value;
		}

		IBasicMap ^PluginManager::Map::get()
		{
			return _map;
		}

		void PluginManager::Map::set(IBasicMap ^value)
		{
			_map = value;
		}

		MenuStrip ^PluginManager::MapMenuStrip::get()
		{
			return _mapMenuStrip;
		}

		void PluginManager::MapMenuStrip::set(MenuStrip ^value)
		{
			if (_pluginMenuIsVisible == true)
			{
				AddPluginMenu();
			}
			if (_pluginMenuIsVisible == false)
			{
				RemovePluginMenu();
			}
			_mapMenuStrip = value;
		}

		ToolStrip ^PluginManager::MapToolstrip::get()
		{
			return _mapToolStrip;
		}

		void PluginManager::MapToolstrip::set(ToolStrip ^value)
		{
			_mapToolStrip = value;
		}

		IBasicMap ^PluginManager::PreviewMap::get()
		{
			return _previewMap;
		}

		void PluginManager::PreviewMap::set(IBasicMap ^value)
		{
			_previewMap = value;
		}

		mwStatusStrip ^PluginManager::StatusStrip::get()
		{
			return _mwStatusStrip;
		}

		void PluginManager::StatusStrip::set(mwStatusStrip ^value)
		{
			_mwStatusStrip = value;
		}

		bool PluginManager::PluginMenuIsVisible::get()
		{
			return _pluginMenuIsVisible;
		}

		void PluginManager::PluginMenuIsVisible::set(bool value)
		{
			if (_pluginMenuIsVisible == false)
			{
				if (value == true)
				{
					AddPluginMenu();
				}
			}
			else
			{
				if (value == false)
				{
					RemovePluginMenu();
				}
			}
			_pluginMenuIsVisible = value;
		}

		void PluginManager::AddPluginMenu()
		{
			if (_mapMenuStrip == nullptr)
			{
				return;
			}
			if (_pluginMenuIsVisible == true)
			{
				return;
			}
			_pluginMenuIsVisible = true;
			//MenuItem mi = _mapMenuStrip.Items["Plug-ins"] as MenuItem;
			//if (mi == null)
			//{
			//    MenuItem mi = _mapMenuStrip.Items.Add("Plug-ins") as MenuItem;
			//}
			//UpdateStore();

		}

		void PluginManager::RemovePluginMenu()
		{
			if (_mapMenuStrip == nullptr)
			{
				return;
			}
			if (_pluginMenuIsVisible == false)
			{
				return;
			}
			// The Find method is not supported by Mono 2.0
			// ToolStripItem[] tsList = _mapMenuStrip.Items.Find("Plug-ins", false);
			List<ToolStripItem^> ^tsList = gcnew List<ToolStripItem^>();
			for each (ToolStripItem ^item in _mapMenuStrip->Items)
			{
				if (item->Text == "Plug-ins")
				{
					tsList->Add(item);
				}
			}
			for each (ToolStripItem ^item in tsList)
			{
				_mapMenuStrip->Items->Remove(item);
			}
			_pluginMenuIsVisible = false;
		}

		void PluginManager::InitializeComponent()
		{
			components = gcnew System::ComponentModel::Container();
		}
	}
}
