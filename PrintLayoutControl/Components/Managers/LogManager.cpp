#include "LogManager.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::PluginInterfaces;
using namespace TopoGraphicxGIS::Main;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Forms;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		LogManager::LogManager()
		{

			InitializeComponent();
			_loggers = gcnew Dictionary<int, ILogger^>();
			_currentKey = 0;
			DefaultLogManager = this;
		}

		IContainer ^LogManager::Components1::get()
		{
			return components;
		}

		int LogManager::AddLogger(ILogger ^Logger)
		{


			// The current key will keep going up even if loggers are removed, just
			// so we don't get into trouble with redundancies.
			_loggers->Add(_currentKey, Logger);
			_currentKey++;
			return _currentKey - 1;
		}

		bool LogManager::RemoveLogger(int Key)
		{
			return _loggers->Remove(Key);
		}

		List<ILogger^> ^LogManager::AddLoggersFromDirectories()
		{
			return nullptr;
			// TO DO: treat this like DataManager does
		}

		void LogManager::Exception(System::Exception ^ex)
		{
			for each (KeyValuePair<int, ILogger^> ^logger in _loggers)
			{
				logger.Value->Exception(ex);
			}
		}

		void LogManager::PublicMethodEntered(String ^MethodName, List<String^> ^Parameters)
		{
			for each (KeyValuePair<int, ILogger^> ^logger in _loggers)
			{
				logger.Value->PublicMethodEntered(MethodName, Parameters);
			}
		}

		void LogManager::PublicMethodLeft(String ^MethodName)
		{
			for each (KeyValuePair<int, ILogger^> ^logger in _loggers)
			{
				logger.Value->PublicMethodLeft(MethodName);
			}
		}

		void LogManager::Status(String ^Message)
		{
			for each (KeyValuePair<int, ILogger^> ^logger in _loggers)
			{
				logger.Value->Status(Message);
			}
		}

		void LogManager::Progress(String ^baseMessage, int percent, String ^message)
		{
			for each (KeyValuePair<int, ILogger^> ^logger in _loggers)
			{
				logger.Value->Progress(baseMessage, percent, message);
			}
		}

		void LogManager::LogMessage(String ^text, DialogResult ^result)
		{
			for each (KeyValuePair<int, ILogger^> ^logger in _loggers)
			{
				logger.Value->MessageBoxShown(text, result);
			}
		}

		void LogManager::LogInput(String ^text, DialogResult ^result, String ^value)
		{
			for each (KeyValuePair<int, ILogger^> ^logger in _loggers)
			{
				logger.Value->InputBoxShown(text, result, value);
			}
		}

		DialogResult ^LogManager::LogMessageBox(IWin32Window ^owner, String ^text)
		{
			DialogResult ^res = MessageBox::Show(owner, text);
			LogMessage(text, res);

			return res;
		}

		DialogResult ^LogManager::LogMessageBox(IWin32Window ^owner, String ^text, String ^caption)
		{
			DialogResult ^res = MessageBox::Show(owner, text, caption);
			LogMessage(text, res);

			return res;
		}

		DialogResult ^LogManager::LogMessageBox(IWin32Window ^owner, String ^text, String ^caption, MessageBoxButtons ^buttons)
		{
			DialogResult ^res = MessageBox::Show(owner, text, caption, buttons);
			LogMessage(text, res);

			return res;
		}

		DialogResult ^LogManager::LogMessageBox(IWin32Window ^owner, String ^text, String ^caption, MessageBoxButtons ^buttons, MessageBoxIcon ^icon)
		{
			DialogResult ^res = MessageBox::Show(owner, text, caption, buttons, icon);
			LogMessage(text, res);

			return res;
		}

		DialogResult ^LogManager::LogMessageBox(IWin32Window ^owner, String ^text, String ^caption, MessageBoxButtons ^buttons, MessageBoxIcon ^icon, MessageBoxDefaultButton ^defaultButton)
		{
			DialogResult ^res = MessageBox::Show(owner, text, caption, buttons, icon, defaultButton);
			LogMessage(text, res);
			return res;
		}

		DialogResult ^LogManager::LogMessageBox(IWin32Window ^owner, String ^text, String ^caption, MessageBoxButtons ^buttons, MessageBoxIcon ^icon, MessageBoxDefaultButton ^defaultButton, MessageBoxOptions ^options)
		{
			DialogResult ^res = MessageBox::Show(owner, text, caption, buttons, icon, defaultButton, options);
			LogMessage(text, res);
			return res;
		}

		DialogResult ^LogManager::LogMessageBox(String ^text)
		{

			DialogResult ^res = MessageBox::Show(text);
			LogMessage(text, res);

			return res;
		}

		DialogResult ^LogManager::LogMessageBox(String ^text, String ^caption)
		{
			DialogResult ^res = MessageBox::Show(text, caption);
			LogMessage(text, res);

			return res;
		}

		DialogResult ^LogManager::LogMessageBox(String ^text, String ^caption, MessageBoxButtons ^buttons)
		{
			DialogResult ^res = MessageBox::Show(text, caption, buttons);
			LogMessage(text, res);

			return res;
		}

		DialogResult ^LogManager::LogMessageBox(String ^text, String ^caption, MessageBoxButtons ^buttons, MessageBoxIcon ^icon)
		{
			DialogResult ^res = MessageBox::Show(text, caption, buttons, icon);
			LogMessage(text, res);

			return res;
		}

		DialogResult ^LogManager::LogMessageBox(String ^text, String ^caption, MessageBoxButtons ^buttons, MessageBoxIcon ^icon, MessageBoxDefaultButton ^defaultButton)
		{
			DialogResult ^res = MessageBox::Show(text, caption, buttons, icon, defaultButton);
			LogMessage(text, res);
			return res;
		}

		DialogResult ^LogManager::LogMessageBox(String ^text, String ^caption, MessageBoxButtons ^buttons, MessageBoxIcon ^icon, MessageBoxDefaultButton ^defaultButton, MessageBoxOptions ^options)
		{
			DialogResult ^res = MessageBox::Show(text, caption, buttons, icon, defaultButton, options);
			LogMessage(text, res);
			return res;
		}

		DialogResult ^LogManager::LogMessageBox(String ^text, String ^caption, MessageBoxButtons ^buttons, MessageBoxIcon ^icon, MessageBoxDefaultButton ^defaultButton, MessageBoxOptions ^options, bool displayHelpButton)
		{
			DialogResult ^res = MessageBox::Show(text, caption, buttons, icon, defaultButton, options, displayHelpButton);
			LogMessage(text, res);
			return res;
		}

		DialogResult ^LogManager::LogInputBox(String ^text, [System::Runtime::InteropServices::Out] String ^%result)
		{

			InputBox ^frm = gcnew InputBox(text);
			if (frm->ShowDialog() != DialogResult::OK)
			{
				result = "";
			}
			else
			{
				result = frm->Result;
			}
			LogInput(text, frm->DialogResult, result);
			return frm->DialogResult;

		}

		DialogResult ^LogManager::LogInputBox(String ^text, String ^caption, [System::Runtime::InteropServices::Out] String ^%result)
		{
			InputBox ^frm = gcnew InputBox(text, caption);
			if (frm->ShowDialog() != DialogResult::OK)
			{
				result = "";
			}
			else
			{
				result = frm->Result;
			}
			LogInput(text, frm->DialogResult, result);
			return frm->DialogResult;
		}

		DialogResult ^LogManager::LogInputBox(String ^text, String ^caption, ValidationTypes ^validation, [System::Runtime::InteropServices::Out] String ^%result)
		{
			InputBox ^frm = gcnew InputBox(text, caption, validation);
			if (frm->ShowDialog() != DialogResult::OK)
			{
				result = "";
			}
			else
			{
				result = frm->Result;
			}
			LogInput(text, frm->DialogResult, result);
			return frm->DialogResult;
		}

		DialogResult ^LogManager::LogInputBox(String ^text, String ^caption, ValidationTypes ^validation, Icon ^icon, [System::Runtime::InteropServices::Out] String ^%result)
		{
			InputBox ^frm = gcnew InputBox(text, caption, validation, icon);
			if (frm->ShowDialog() != DialogResult::OK)
			{
				result = "";
			}
			else
			{
				result = frm->Result;
			}
			LogInput(text, frm->DialogResult, result);
			return frm->DialogResult;
		}

		DialogResult ^LogManager::LogInputBox(Form ^owner, String ^text, [System::Runtime::InteropServices::Out] String ^%result)
		{

			InputBox ^frm = gcnew InputBox(owner, text);
			if (frm->ShowDialog() != DialogResult::OK)
			{
				result = "";
			}
			else
			{
				result = frm->Result;
			}
			LogInput(text, frm->DialogResult, result);
			return frm->DialogResult;

		}

		DialogResult ^LogManager::LogInputBox(Form ^owner, String ^text, String ^caption, [System::Runtime::InteropServices::Out] String ^%result)
		{
			InputBox ^frm = gcnew InputBox(owner, text, caption);
			if (frm->ShowDialog() != DialogResult::OK)
			{
				result = "";
			}
			else
			{
				result = frm->Result;
			}
			LogInput(text, frm->DialogResult, result);
			return frm->DialogResult;
		}

		DialogResult ^LogManager::LogInputBox(Form ^owner, String ^text, String ^caption, ValidationTypes ^validation, [System::Runtime::InteropServices::Out] String ^%result)
		{
			InputBox ^frm = gcnew InputBox(owner, text, caption, validation);
			if (frm->ShowDialog() != DialogResult::OK)
			{
				result = "";
			}
			else
			{
				result = frm->Result;
			}
			LogInput(text, frm->DialogResult, result);
			return frm->DialogResult;
		}

		DialogResult ^LogManager::LogInputBox(Form ^owner, String ^text, String ^caption, ValidationTypes ^validation, Icon ^icon, [System::Runtime::InteropServices::Out] String ^%result)
		{
			InputBox ^frm = gcnew InputBox(owner, text, caption, validation, icon);
			if (frm->ShowDialog() != DialogResult::OK)
			{
				result = "";
			}
			else
			{
				result = frm->Result;
			}
			LogInput(text, frm->DialogResult, result);
			return frm->DialogResult;
		}

		List<String^> ^LogManager::Directories::get()
		{
			return _directories;
		}

		void LogManager::Directories::set(List<String^> ^value)
		{
			_directories = value;
		}

		void LogManager::InitializeComponent()
		{
			components = gcnew System::ComponentModel::Container();
		}
	}
}
