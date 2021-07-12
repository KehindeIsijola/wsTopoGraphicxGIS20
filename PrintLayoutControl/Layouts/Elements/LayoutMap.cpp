#include "LayoutMap.h"
//#include "C:/TopoGraphicxGIS20/Geometries/Envelope.h"

using namespace System;
using namespace System::Drawing;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Geometries;
using namespace Map;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Layout
	{
		namespace Elements
		{

			Geometries::Envelope ^LayoutMap::Envelope::get()
			{
				return _envelope;
			}

			void LayoutMap::Envelope::set(Geometries::Envelope ^value)
			{
				Geometries::Envelope ^tempEnv = gcnew Geometries::Envelope();
				if (value->Width / value->Height < Size.Width / Size.Height)
				{
					double yCenter = value->Minimum->Y + (value->Height / 2.0);
					double deltaY = (value->Width / Size.Width * Size.Height) / 2.0;
					tempEnv->Minimum->Y = yCenter - deltaY;
					tempEnv->Maximum->Y = yCenter + deltaY;
					tempEnv->Minimum->X = value->Minimum->X;
					tempEnv->Maximum->X = value->Maximum->X;
				}
				else
				{
					double xCenter = value->Minimum->X + (value->Width / 2.0);
					double deltaX = (value->Height / Size.Height * Size.Width) / 2.0;
					tempEnv->Minimum->X = xCenter - deltaX;
					tempEnv->Maximum->X = xCenter + deltaX;
					tempEnv->Minimum->Y = value->Minimum->Y;
					tempEnv->Maximum->Y = value->Maximum->Y;
				}
				_envelope = tempEnv;
				_extentChanged = true;
				OnThumbnailChanged();
				OnInvalidate();
			}

			Map::MapControl ^LayoutMap::MapControl::get()
			{
				return _mapControl;
			}

			void LayoutMap::MapControl::set(Map::MapControl ^value)
			{
				_mapControl = value;
			}

			int LayoutMap::Scale::get()
			{
				if (_mapControl->Layers->Count < 1)
				{
					return (100000);
				}
				return Convert::ToInt32((UnitMeterConversion() * _envelope->Width * 39.3700787 * 100) / Size.Width);
			}

			void LayoutMap::Scale::set(int value)
			{
				if (_mapControl->Layers->Count < 1)
				{
					return;
				}
				Geometries::Envelope ^tempEnv = Envelope;
				double xtl = tempEnv->X;
				double ytl = tempEnv->Y;
				tempEnv->Width = (value * Size.Width) / (UnitMeterConversion() * 39.3700787 * 100);
				tempEnv->Height = (value * Size.Height) / (UnitMeterConversion() * 39.3700787 * 100);
				tempEnv->X = xtl;
				tempEnv->Y = ytl;
				Envelope = tempEnv;
			}

			double LayoutMap::UnitMeterConversion()
			{
				if (_mapControl == nullptr)
				{
					return 1;
				}
				if (_mapControl->Layers->Count == 0)
				{
					return 1;
				}
				if (_mapControl->Layers[0]->DataSet == nullptr)
				{
					return 1;
				}
				if (_mapControl->Layers[0]->DataSet->Projection == nullptr)
				{
					return 1;
				}
				if (_mapControl->Layers[0]->DataSet->Projection->IsLatLon)
				{
					return _mapControl->Layers[0]->DataSet->Projection->GeographicInfo.Unit.Radians * 6354101.943;
				}
				return _mapControl->Layers[0]->DataSet->Projection->Unit.Meters;
			}

			LayoutMap::LayoutMap()
			{
				Name = "Map";
			}

			LayoutMap::LayoutMap(Map::MapControl ^mapControl)
			{
				Name = "Map";
				_mapControl = mapControl;
				_envelope = _mapControl->Extents;
				ResizeStyle = Layout::ResizeStyle::NoScaling;
			}

			void LayoutMap::OnSizeChanged()
			{
				if (Resizing == false)
				{
					//If the size has never been set before we set the maps extent to that of the map
					if (_oldRectangle->Width == 0 && _oldRectangle->Height == 0)
					{
						Envelope = MapControl->Extents;
					}
					else
					{
					//	double dx = Geometries::Envelope::Width / _oldRectangle->Width;
					//	double dy = Geometries::Envelope::Height / _oldRectangle->Height;
						double dx = _envelope->Width / _oldRectangle->Width;
						double dy = _envelope->Height / _oldRectangle->Height;
						Geometries::Envelope ^newEnv = Geometries::Envelope::Copy();

						newEnv->Width = newEnv->Width + ((System::Drawing::Rectangle::Width - _oldRectangle->Width) * dx);
						newEnv->Height = newEnv->Height + ((Rectangle::Height - _oldRectangle->Height) * dy);
						newEnv->X = Envelope->X;
						newEnv->Y = Envelope->Y;

						Envelope = newEnv;
					}
					_oldRectangle = gcnew RectangleF(LocationF, Size);
				}

				LayoutElement::OnSizeChanged();
			}

			void LayoutMap::ZoomToFullExtent()
			{
				Envelope = MapControl->Envelope;
				LayoutElement::OnThumbnailChanged();
				LayoutElement::OnInvalidate();
			}

			void LayoutMap::ZoomViewExtent()
			{
				Envelope = _mapControl->Extents;
			}

			void LayoutMap::PanMap(double x, double y)
			{
				Envelope = gcnew Geometries::Envelope(Envelope->Minimum->X - x, Envelope->Maximum->X - x, Envelope->Minimum->Y - y, Envelope->Maximum->Y - y);
			}

			void LayoutMap::Draw(Graphics ^g, bool printing)
			{
				if (printing == false)
				{
					if (MapControl->Layers->Count <= 0 || Convert::ToInt32(Size.Width) <= 0 || Convert::ToInt32(Size.Height) <= 0)
					{
						return;
					}

					if (_buffer != nullptr && ((_buffer->Width != Convert::ToInt32(Size.Width * 96 / 100) || _buffer->Height != Convert::ToInt32(Size.Height * 96 / 100)) || _extentChanged))
					{
						_extentChanged = false;
						delete _buffer;
						_buffer = nullptr;
					}

					if (_buffer == nullptr)
					{
						_buffer = gcnew Bitmap(Convert::ToInt32(Size.Width * 96 / 100), Convert::ToInt32(Size.Height * 96 / 100), System::Drawing::Imaging::PixelFormat::Format32bppArgb);
						_buffer->SetResolution(96, 96);
						Graphics ^graph = Graphics::FromImage(_buffer);
						_mapControl->Print(graph, gcnew System::Drawing::Rectangle(0, 0, _buffer->Width, _buffer->Height), _envelope);
					//	MapControl->Print(graph, gcnew System::Drawing::Rectangle(0, 0, _buffer->Width, _buffer->Height), _envelope);
						delete graph;
					}
					g->DrawImage(_buffer, Rectangle);
				}
				else
				{
					MapControl->Print(g, gcnew System::Drawing::Rectangle(Location->X, Location->Y, Convert::ToInt32(Size.Width), Convert::ToInt32(Size.Height)), _envelope);
				}
			}
		}
	}
}
