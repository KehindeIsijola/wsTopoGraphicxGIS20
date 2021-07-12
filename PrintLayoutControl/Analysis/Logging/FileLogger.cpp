#include "FileLogger.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Diagnostics;
using namespace MapWindow::PluginInterfaces;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Logging
		{

			String ^FileLogger::DebugFile::get()
			{
				return _debugFile;
			}

			void FileLogger::DebugFile::set(String ^value)
			{
				_debugFile = value;
			}

			void FileLogger::Exception(System::Exception ^ex)
			{
				Debug::WriteLine(ex->ToString());
				if (_debugFile != nullptr)
				{
					System::IO::TextWriter ^tw = gcnew System::IO::StreamWriter(_debugFile, true);
					tw->WriteLine(ex->ToString());
				}
			}

			void FileLogger::PublicMethodEntered(String ^MethodName, List<String^> ^Parameters)
			{
				String ^message = "Entering: " + MethodName + "(\n";


				for (int I = 0; I < Parameters->Count; I++)
				{
					message += "     " + Parameters[I] + "\n";
				}
				message += ") at " + DateTime::Now.ToShortDateString() + ": " + DateTime::Now.ToShortTimeString();
				Debug::WriteLine(message);
				if (_debugFile != nullptr)
				{
					System::IO::TextWriter ^tw = gcnew System::IO::StreamWriter(_debugFile, true);
					tw->WriteLine(message);
				}
			}

			void FileLogger::PublicMethodLeft(String ^MethodName)
			{
				String ^message = "Leaving: " + MethodName;
				Debug::WriteLine(message);
				if (_debugFile != nullptr)
				{
					System::IO::TextWriter ^tw = gcnew System::IO::StreamWriter(_debugFile, true);
					tw->WriteLine(message);
				}
			}

			void FileLogger::Status(String ^Message)
			{
				String ^message = "Status: " + Message;
				Debug::WriteLine(message);
				if (_debugFile != nullptr)
				{
					System::IO::TextWriter ^tw = gcnew System::IO::StreamWriter(_debugFile, true);
					tw->WriteLine(message);
				}
			}

			void FileLogger::Progress(String ^baseMessage, int percent, String ^message)
			{
				// We don't actually want to save progress messages to the file
			}

			void FileLogger::MessageBoxShown(String ^MessageText, System::Windows::Forms::DialogResult ^result)
			{

				// This can be fleshed out later
				String ^message = "Messagebox Shown: " + MessageText + " and the user chose: " + result;
				Debug::WriteLine(message);
				if (_debugFile != nullptr)
				{
					System::IO::TextWriter ^tw = gcnew System::IO::StreamWriter(_debugFile, true);
					tw->WriteLine(message);
				}
			}

			void FileLogger::InputBoxShown(String ^MessageText, System::Windows::Forms::DialogResult ^result, String ^value)
			{
				// This can be fleshed out later
				String ^message = "InputBox Shown: " + MessageText + " and the user entered: " + value + " and the result was " + result;
				Debug::WriteLine(message);
				if (_debugFile != nullptr)
				{
					System::IO::TextWriter ^tw = gcnew System::IO::StreamWriter(_debugFile, true);
					tw->WriteLine(message);
				}

			}

			String ^FileLogger::MethodCallingLogger()
			{
				try
				{
					StackTrace ^myStackTrace = gcnew StackTrace(true);
					System::Reflection::Module ^myModule = myStackTrace->GetFrame(0)->GetMethod()->Module;
					int iFrame = 2;
					StackFrame ^lFrame = myStackTrace->GetFrame(iFrame);
					try
					{
						while (iFrame < myStackTrace->FrameCount && lFrame->GetMethod()->Module->Equals(myModule))
						{
							iFrame += 1;
							lFrame = myStackTrace->GetFrame(iFrame);
						}
					}
					catch (...)
					{
						// could not go farther up the stack
					}
					String ^lFrameFilename = lFrame->GetFileName();
					if (lFrameFilename != nullptr)
					{
						return System::IO::Path::GetFileName(lFrameFilename) + ": " + lFrame->GetMethod()->Name;
					}
					return lFrame->GetMethod()->Name;
				}
				catch (...)
				{
					return nullptr;
				}
			}

			String ^FileLogger::Description::get()
			{
				return "This is a default file logger in MapWindow illustrating how to implement the interface for logging.";
			}

			int FileLogger::Key::get()
			{
				return _key;
			}

			void FileLogger::Key::set(int value)
			{
				_key = value;
			}
		}
	}
}
