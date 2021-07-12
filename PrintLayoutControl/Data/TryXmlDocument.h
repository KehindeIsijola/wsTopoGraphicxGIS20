#pragma once

using namespace System;

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 1/16/2009 4:22:19 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Xml;
using namespace System::Drawing;
using namespace System::IO;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Data
	{


		/// <summary>
		/// TryXmlDocument
		/// </summary>
		public ref class TryXmlDocument
		{
			#pragma region Private Variables

		private:
			XmlElement ^_currentElement;
			XmlDocument ^_doc;
			String ^_filename;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of TryXmlDocument
			/// </summary>
		public:
			TryXmlDocument();

			#pragma endregion

			#pragma region Methods


			/// <summary>
			/// This changes CurrentNode to the child node with the specified name.
			/// If there are no child nodes, or the child node is not found, this returns false.
			/// If the navigation is successful, this returns true.
			/// </summary>
			/// <param name="name"></param>
			/// <returns></returns>
			bool NavigateToChild(String ^name);

			/// <summary>
			/// Attempts to navigate to the parent.
			/// </summary>
			/// <returns></returns>
			bool NavigateToParent();

			/// <summary>
			/// Opens the specified
			/// </summary>
			void Open(String ^filename);

			/// <summary>
			/// Attempts to read the string for the specified value.  This will first test to see if the
			/// attribute exists and encloses the test in a try block.  If it fails or the node does not
			/// exist, the default value is returned.
			/// </summary>
			/// <param name="attribute">The string name for the attribute to read from the CurrentElement.</param>
			/// <returns>A string specifying the value</returns>
			/// <exception cref="TryXMLDocumentException">CurrentElement Not Specified</exception>
			String ^ReadText(String ^attribute);

			/// <summary>
			/// Attempts to read the color from a text representation of an argb integer value.
			/// </summary>
			/// <param name="attribute">The name of the attribute to read from the CurrentElement</param>
			/// <returns>A Color structure</returns>
			/// <exception cref="TryXMLDocumentException">CurrentElement Not Specified</exception>
			Color ReadColor(String ^attribute);

			/// <summary>
			/// Attempts to read the boolean value from the specified attribute, translating it from
			/// a text equivalent.
			/// </summary>
			/// <param name="attribute">The string name of the attribute to read from the CurrentElement</param>
			/// <returns>A boolean value based on parsing the text.</returns>
			/// <exception cref="TryXMLDocumentException">CurrentElement Not Specified</exception>
			bool ReadBool(String ^attribute);

			/// <summary>
			/// Attempts to read the integer value from the specified attribute, translating it from
			/// a text equivalent via parsing.
			/// </summary>
			/// <param name="attribute">The string name of the attribute to read from the CurrentElement</param>
			/// <returns>An integer parsed from the inner text of the specified attribute on the CurrentElement</returns>
			/// <exception cref="TryXMLDocumentException">CurrentElement Not Specified</exception>
			int ReadInteger(String ^attribute);

			/// <summary>
			/// Attempts to read the double value from the specified attribute, translating it from
			/// a text equivalent via parsing.
			/// </summary>
			/// <param name="attribute">The string name of the attribute to read from the CurrentElement</param>
			/// <returns>A double value parsed from the inner text of the specified attribute on the CurrentElement</returns>
			/// <exception cref="TryXMLDocumentException">CurrentElement Not Specified</exception>
			double ReadDouble(String ^attribute);


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the filename for this document.
			/// </summary>
			property String ^Filename
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets or sets the XmlDocument that this class uses for data access.
			/// </summary>
			property XmlDocument ^Document
			{
				XmlDocument ^get();
				void set(XmlDocument ^value);
			}

			/// <summary>
			/// Gets or sets the current node that should be referenced for reading attributes.
			/// </summary>
			property XmlElement ^CurrentElement
			{
				XmlElement ^get();
				void set(XmlElement ^value);
			}

			#pragma endregion



		};
	}
}
