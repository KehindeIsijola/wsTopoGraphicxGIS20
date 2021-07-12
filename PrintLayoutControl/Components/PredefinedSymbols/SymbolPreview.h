#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Components.PredefinedSymbols.dll Alpha
// Description:  The basic module for TopoGraphicxGIS.Components.PredefinedSymbols version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.Components.PredefinedSymbols.dll version 6.0
//
// The Initial Developer of this Original Code is Jiri Kadlec. Created 5/19/2009 9:56:08 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Data;
using namespace System::Linq;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Drawing;
using namespace System::Drawing::Drawing2D;

namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// This component displays the preview of a feature symbolizer
		/// </summary>
		public ref class SymbolPreview : Control
		{
			#pragma region Events

			#pragma endregion

			#pragma region Private Variables

		private:
			IFeatureSymbolizer ^_symbolizer;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of SymbolPreview control
			/// </summary>
		public:
			SymbolPreview();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Updates the preview display using the specified symbolizer
			/// </summary>
			/// <param name="symbolizer">The symbolizer displayed in the preview</param>
			void UpdatePreview(IFeatureSymbolizer ^symbolizer);

		private:
			void DrawLineSymbolizer(LineSymbolizer ^sym, Graphics ^g, Rectangle ^rect);

			void DrawPointSymbolizer(PointSymbolizer ^sym, Graphics ^g, Rectangle ^rect);

			void DrawPolygonSymbolizer(PolygonSymbolizer ^sym, Graphics ^g, Rectangle ^rect);

			/// <summary>
			/// Cancels the on paint background event to prevent flicker
			/// </summary>
			/// <param name="pevent"></param>
		protected:
			virtual void OnPaintBackground(PaintEventArgs ^pevent) override;

			/// <summary>
			/// 
			/// </summary>
			/// <param name="e"></param>
			virtual void OnPaint(PaintEventArgs ^e) override;

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// The feature symbolizer displayed in the preview
			/// </summary>
		public:
			[DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property IFeatureSymbolizer ^Symbolizer
			{
				IFeatureSymbolizer ^get();

				void set(IFeatureSymbolizer ^value);
			}

			#pragma endregion

			#pragma region Event Handlers

			#pragma endregion

		};
	}
}
