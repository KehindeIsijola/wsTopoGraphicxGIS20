#include "PluginToken.h"
#include "PluginAttribute.h"

using namespace System;
using namespace System::Reflection;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		PluginToken::PluginToken(TopoGraphicxGISPluginAttribute ^attribute, String ^assemblyPath, Type ^pluginType)
		{
			_name = attribute->Name;
			_version = attribute->Version;
			_author = attribute->Author;
			_assemblyPath = assemblyPath;
			_pluginType = pluginType;

		}

generic<typename TPlugin> where TPlugin: ref class
		TPlugin PluginToken::CreateInstance()
		{
			Assembly ^asm_Renamed = Assembly::LoadFrom(_assemblyPath);
			Object ^result = asm_Renamed->CreateInstance(_pluginType->FullName);
			return dynamic_cast<TPlugin^>(result);
		}

		bool PluginToken::CanBecome(Type ^interfaceType)
		{
			array<Type^> ^interfaces = PluginType->GetInterfaces();
			for each (Type ^t in interfaces)
			{
				if (t == interfaceType)
				{
					return true;
				}
			}
			return false;
		}

		String ^PluginToken::Author::get()
		{
			return _author;
		}

		void PluginToken::Author::set(String ^value)
		{
			_author = value;
		}

		bool PluginToken::Enabled::get()
		{
			return _enabled;
		}

		void PluginToken::Enabled::set(bool value)
		{
			_enabled = value;
		}

		String ^PluginToken::Name::get()
		{
			return _name;
		}

		void PluginToken::Name::set(String ^value)
		{
			_name = value;
		}

		Type ^PluginToken::PluginType::get()
		{
			return _pluginType;
		}

		void PluginToken::PluginType::set(Type ^value)
		{
			_pluginType = value;
		}

		String ^PluginToken::UniqueName::get()
		{
			return _uniqueName;
		}

		void PluginToken::UniqueName::set(String ^value)
		{
			_uniqueName = value;
		}

		String ^PluginToken::Version::get()
		{
			return _version;
		}

		void PluginToken::Version::set(String ^value)
		{
			_version = value;
		}
	}
}
