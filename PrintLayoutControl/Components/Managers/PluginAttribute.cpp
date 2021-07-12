#include "PluginAttribute.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		TopoGraphicxGISPluginAttribute::TopoGraphicxGISPluginAttribute(String ^name)
		{
			_name = name;
		}

		String ^TopoGraphicxGISPluginAttribute::ToString()
		{
			String ^value = "Name:" + _name;
			if (_author != nullptr)
			{
				value += " Author:" + _author;
			}
			if (_version != nullptr)
			{
				value += " Version:" + _version->ToString();
			}
			return value;
		}

		String ^TopoGraphicxGISPluginAttribute::Author::get()
		{
			return _author;
		}

		void TopoGraphicxGISPluginAttribute::Author::set(String ^value)
		{
			_author = value;
		}

		String ^TopoGraphicxGISPluginAttribute::Name::get()
		{
			return _name;
		}

		String ^TopoGraphicxGISPluginAttribute::Version::get()
		{
			return _version;
		}

		void TopoGraphicxGISPluginAttribute::Version::set(String ^value)
		{
			_version = value;
		}

		String ^TopoGraphicxGISPluginAttribute::UniqueName::get()
		{
			return _uniqueName;
		}

		void TopoGraphicxGISPluginAttribute::UniqueName::set(String ^value)
		{
			_uniqueName = value;
		}
	}
}
