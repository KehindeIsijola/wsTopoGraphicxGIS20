#include "Stroke.h"
#include "SimpleStroke.h"
#include "CartographicStroke.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Xml::Serialization;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		Color ^Stroke::GetColor()
		{
			return Color::Gray;
		}

		void Stroke::SetColor(Color ^color)
		{

		}

		void Stroke::CreateNew(StrokeStyles style)
		{
			switch (style)
			{
				case StrokeStyles::Simple:
					_innerStroke = gcnew SimpleStroke();
					break;
				case StrokeStyles::Catographic:
					_innerStroke = gcnew CartographicStroke();
					break;
			}
		}

		void Stroke::DrawPath(Graphics ^g, GraphicsPath ^path, double scaleWidth)
		{

			if (_innerStroke != nullptr)
			{
				_innerStroke->DrawPath(g, path, scaleWidth);
				return;
			}
			Pen ^p = ToPen(scaleWidth);
			try
			{
				g->DrawPath(p, path);
			}
			catch (Exception ^ex)
			{
				System::Diagnostics::Debug::WriteLine("Writeline Stroke.DrawPath:" + ex);
			}
			delete p;
		}

		Pen ^Stroke::ToPen(double width)
		{
			if (_innerStroke != nullptr)
			{
				return _innerStroke->ToPen(width);
			}
			return gcnew Pen(Color::Black, safe_cast<float>(width));
		}

		void Stroke::WriteXml(System::IO::Stream ^stream)
		{
			XmlSerializer ^serializer = gcnew XmlSerializer(_innerStroke->GetType());
			serializer->Serialize(stream, _innerStroke);
		}

		void Stroke::WriteXml(System::Xml::XmlWriter ^writer)
		{
			XmlSerializer ^serializer = gcnew XmlSerializer(_innerStroke->GetType());
			serializer->Serialize(writer, _innerStroke);

		}

		StrokeStyles Stroke::StrokeStyle::get()
		{
			if (_innerStroke != nullptr)
			{
				return _innerStroke->StrokeStyle;
			}
			return StrokeStyles::Simple;
		}
	}
}
