using namespace System;

#include "TryXmlDocument.h"

using namespace System::Xml;
using namespace System::Drawing;
using namespace System::IO;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		TryXmlDocument::TryXmlDocument()
		{
			_doc = gcnew XmlDocument();
		}

		bool TryXmlDocument::NavigateToChild(String ^name)
		{
			if (_currentElement->HasChildNodes == false)
			{
				return false;
			}
			for each (XmlElement ^node in _currentElement->ChildNodes)
			{
				if (node->Name == name)
				{
					_currentElement = node;
					return true;
				}
			}
			// node was not found
			return false;
		}

		bool TryXmlDocument::NavigateToParent()
		{
			if (_currentElement->ParentNode != nullptr)
			{
				_currentElement = dynamic_cast<XmlElement^>(_currentElement->ParentNode);
				if (_currentElement != nullptr)
				{
					return true;
				}
			}
			// this node may be a root node with no parent
			return false;
		}

		void TryXmlDocument::Open(String ^filename)
		{
			if (File::Exists(filename) == false)
			{
				throw gcnew FileNotFoundLogException(filename);
			}

			_doc->Load(filename);
			_currentElement = _doc->DocumentElement;
		}

		String ^TryXmlDocument::ReadText(String ^attribute)
		{
			if (_currentElement == nullptr)
			{
				throw gcnew TryXMLDocumentException(MessageStrings::CurrentElementNotSpecified);
			}
			String ^result = "";
			try
			{
				if (_currentElement->HasAttribute(attribute))
				{
					result = _currentElement->GetAttribute(attribute);
				}
			}
			catch (...)
			{
			}
			return result;
		}

		Color TryXmlDocument::ReadColor(String ^attribute)
		{
			if (_currentElement == nullptr)
			{
				throw gcnew TryXMLDocumentException(MessageStrings::CurrentElementNotSpecified);
			}
			Color result = Color::Empty;
			try
			{
				if (_currentElement->HasAttribute(attribute))
				{
					String ^txtCol = _currentElement->GetAttribute(attribute);
					result = Color::FromArgb(int::Parse(txtCol));
				}
			}
			catch (...)
			{
			}
			return result;
		}

		bool TryXmlDocument::ReadBool(String ^attribute)
		{
			if (_currentElement == nullptr)
			{
				throw gcnew TryXMLDocumentException(MessageStrings::CurrentElementNotSpecified);
			}
			bool result = false;
			try
			{
				if (_currentElement->HasAttribute(attribute))
				{
					result = bool::Parse(_currentElement->GetAttribute(attribute));
				}
			}
			catch (...)
			{
			}
			return result;
		}

		int TryXmlDocument::ReadInteger(String ^attribute)
		{
			if (_currentElement == nullptr)
			{
				throw gcnew TryXMLDocumentException(MessageStrings::CurrentElementNotSpecified);
			}
			int result = 0;
			try
			{
				if (_currentElement->HasAttribute(attribute))
				{
					result = int::Parse(_currentElement->GetAttribute(attribute));
				}
			}
			catch (...)
			{
			}
			return result;
		}

		double TryXmlDocument::ReadDouble(String ^attribute)
		{
			if (_currentElement == nullptr)
			{
				throw gcnew TryXMLDocumentException(MessageStrings::CurrentElementNotSpecified);
			}
			double result = 0.0;
			try
			{
				if (_currentElement->HasAttribute(attribute))
				{
					result = double::Parse(_currentElement->GetAttribute(attribute));
				}
			}
			catch (...)
			{
			}
			return result;
		}

		String ^TryXmlDocument::Filename::get()
		{
			return _filename;
		}

		void TryXmlDocument::Filename::set(String ^value)
		{
			_filename = value;
		}

		XmlDocument ^TryXmlDocument::Document::get()
		{
			return _doc;
		}

		void TryXmlDocument::Document::set(XmlDocument ^value)
		{
			_doc = value;
		}

		XmlElement ^TryXmlDocument::CurrentElement::get()
		{
			return _currentElement;
		}

		void TryXmlDocument::CurrentElement::set(XmlElement ^value)
		{
			_currentElement = value;
		}
	}
}
