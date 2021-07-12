#include "PluginManager.h"
#include "TopoGraphicxGIS.Map.IMap.h"
#include "../PlugIn/IMapPlugin.h"
#include "../PlugIn/IMapPluginArgs.h"
#include "../PlugIn/MapPluginArgs.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Collections::ObjectModel;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::ComponentModel;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Map;
namespace TopoGraphicxGIS
{
	namespace Map
	{

		PluginManager::PluginManager()
		{
			InitializeComponent();
			_directories = gcnew List<String^>();
			_geoPlugins = gcnew List<IMapPlugin^>();
			_directories->Add("Plugins");
			_tokenPlugins = gcnew Dictionary<PluginToken^, IMapPlugin^>();
		}

		void PluginManager::Update()
		{
			_tokenManager = gcnew TokenManager();
			_tokenManager->Directories = _directories;
			_tokenManager->UpdateStore();
			if (_mainMenu != nullptr)
			{
				array<ToolStripItem^> ^items = _mainMenu->Items.Find("Plug-ins", true);
				ToolStripMenuItem ^mi = nullptr;
				if (items->Length > 0)
				{
					mi = dynamic_cast<ToolStripMenuItem^>(items[0]);
				}
				if (mi == nullptr)
				{
					mi = dynamic_cast<ToolStripMenuItem^>(_mainMenu->Items->Add("Plug-ins"));
				}
				IMapPluginArgs ^args = gcnew GeoPluginArgs(_map, _legend, _mainMenu, _toolStrip, _progressHandler, _geoPlugins, _toolStripContainer);
				for each (PluginToken ^token in _tokenManager->Tokens)
				{
					bool isGeoPlugin = false;
					array<Type^> ^interfaces = token->PluginType.GetInterfaces();
					for each (Type ^t in interfaces)
					{
						if (t == IMapPlugin::typeid)
						{
							isGeoPlugin = true;
							break;
						}
					}
					ToolStripMenuItem ^tsmi = gcnew ToolStripMenuItem(token->Name);
					tsmi->Click += gcnew EventHandler(this, &PluginManager::tsmi_Click);
					tsmi->Image = Images::InactivePlugin::ToBitmap();
					tsmi->DisplayStyle = ToolStripItemDisplayStyle::ImageAndText;
					tsmi->Tag = token;
					mi->DropDownItems->Add(tsmi);
					if (token->Enabled == true && isGeoPlugin)
					{
						IMapPlugin ^gp = token->CreateInstance<IMapPlugin^>();
						gp->Initialize(args);
						_geoPlugins->Add(gp);
						mi->Checked = true;

					}

				}

			}
		}

		void PluginManager::tsmi_Click(Object ^sender, EventArgs ^e)
		{
			ToolStripMenuItem ^tsmi = dynamic_cast<ToolStripMenuItem^>(sender);
			tsmi->Checked = !tsmi->Checked;
			PluginToken ^token = dynamic_cast<PluginToken^>(tsmi->Tag);
			if (tsmi->Checked)
			{
				tsmi->Image = Images::ActivePlugin::ToBitmap();
				token->Enabled = true;
				ActivateToken(token);
			}
			else
			{
				tsmi->Image = Images::InactivePlugin::ToBitmap();
				token->Enabled = false;
				DeactivateToken(token);
			}

		}

		void PluginManager::ActivateToken(PluginToken ^token)
		{
			IMapPlugin ^gp = nullptr;
			if (_tokenPlugins->ContainsKey(token))
			{
				gp = _tokenPlugins[token];
			}
			else
			{
				gp = token->CreateInstance<IMapPlugin^>();
				IMapPluginArgs ^args = gcnew GeoPluginArgs(_map, _legend, _mainMenu, _toolStrip, _progressHandler, _geoPlugins, _toolStripContainer);
				gp->Initialize(args);
				_tokenPlugins->Add(token, gp);
			}

			_geoPlugins->Add(gp);
			gp->Activate();

		}

		void PluginManager::DeactivateToken(PluginToken ^token)
		{
			token->Enabled = false;
			IMapPlugin ^gp = _tokenPlugins[token];
			gp->Deactivate();
			// Remove from the "loaded plugins" list
			_geoPlugins->Remove(_tokenPlugins[token]);
		}

		IMap ^PluginManager::Map::get()
		{
			return _map;
		}

		void PluginManager::Map::set(IMap ^value)
		{
			_map = value;
		}

		ILegend ^PluginManager::Legend::get()
		{
			return _legend;
		}

		void PluginManager::Legend::set(ILegend ^value)
		{
			_legend = value;
		}

		ToolStripContainer ^PluginManager::ToolStripContainer::get()
		{
			return _toolStripContainer;
		}

		void PluginManager::ToolStripContainer::set(ToolStripContainer ^value)
		{
			_toolStripContainer = value;
		}

		MenuStrip ^PluginManager::MainMenu::get()
		{
			return _mainMenu;
		}

		void PluginManager::MainMenu::set(MenuStrip ^value)
		{
			_mainMenu = value;
		}

		ToolStrip ^PluginManager::MainToolStrip::get()
		{
			return _toolStrip;
		}

		void PluginManager::MainToolStrip::set(ToolStrip ^value)
		{
			_toolStrip = value;
		}

		IProgressHandler ^PluginManager::ProgressHandler::get()
		{
			return _progressHandler;
		}

		void PluginManager::ProgressHandler::set(IProgressHandler ^value)
		{
			_progressHandler = value;
		}

		List<IMapPlugin^> ^PluginManager::Plugins::get()
		{
			return _geoPlugins;
		}

		void PluginManager::Plugins::set(List<IMapPlugin^> ^value)
		{
			_geoPlugins = value;
		}

		List<String^> ^PluginManager::Directories::get()
		{
			return _directories;
		}

		void PluginManager::Directories::set(List<String^> ^value)
		{
			_directories = value;
		}

		void PluginManager::InitializeComponent()
		{
			components = gcnew System::ComponentModel::Container();
		}
	}
}
