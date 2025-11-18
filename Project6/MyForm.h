#include <cstdlib>
#include <ctime>
#pragma once

namespace LabQueue {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::Collections::Generic;

	public ref class MyForm : public System::Windows::Forms::Form
	{
	public:
		MyForm(void)
		{
			InitializeComponent();
			srand((unsigned int)time(0));

			// Створення черги
			myQueue = gcnew System::Collections::Generic::Queue<int>();

			textBoxSize->Text = "10";
		}

	protected:
		~MyForm()
		{
			if (components) delete components;
		}

		// Змінні
	private: System::Collections::Generic::Queue<int>^ myQueue;
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::TextBox^ textBoxSize;
	private: System::Windows::Forms::ListBox^ listBoxQueue;
	private: System::Windows::Forms::Button^ buttonAdd;
	private: System::Windows::Forms::Button^ buttonRemove;
	private: System::Windows::Forms::Button^ buttonCalc;
	private: System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		   void InitializeComponent(void)
		   {
			   this->label1 = (gcnew System::Windows::Forms::Label());
			   this->textBoxSize = (gcnew System::Windows::Forms::TextBox());
			   this->listBoxQueue = (gcnew System::Windows::Forms::ListBox());
			   this->buttonAdd = (gcnew System::Windows::Forms::Button());
			   this->buttonRemove = (gcnew System::Windows::Forms::Button());
			   this->buttonCalc = (gcnew System::Windows::Forms::Button());
			   this->SuspendLayout();

			   // label1
			   this->label1->AutoSize = true;
			   this->label1->Location = System::Drawing::Point(20, 20);
			   this->label1->Name = L"label1";
			   this->label1->Size = System::Drawing::Size(90, 16);
			   this->label1->Text = L"Розмір черги:";

			   // textBoxSize
			   this->textBoxSize->Location = System::Drawing::Point(120, 20);
			   this->textBoxSize->Name = L"textBoxSize";
			   this->textBoxSize->Size = System::Drawing::Size(60, 22);

			   // listBoxQueue (Для відображення)
			   this->listBoxQueue->FormattingEnabled = true;
			   this->listBoxQueue->ItemHeight = 16;
			   this->listBoxQueue->Location = System::Drawing::Point(24, 60);
			   this->listBoxQueue->Name = L"listBoxQueue";
			   this->listBoxQueue->Size = System::Drawing::Size(186, 260);

			   // buttonAdd
			   this->buttonAdd->Location = System::Drawing::Point(240, 60);
			   this->buttonAdd->Name = L"buttonAdd";
			   this->buttonAdd->Size = System::Drawing::Size(160, 40);
			   this->buttonAdd->Text = L"Додати елемент";
			   this->buttonAdd->UseVisualStyleBackColor = true;
			   this->buttonAdd->Click += gcnew System::EventHandler(this, &MyForm::buttonAdd_Click);

			   // buttonRemove
			   this->buttonRemove->Location = System::Drawing::Point(240, 110);
			   this->buttonRemove->Name = L"buttonRemove";
			   this->buttonRemove->Size = System::Drawing::Size(160, 40);
			   this->buttonRemove->Text = L"Видалити";
			   this->buttonRemove->UseVisualStyleBackColor = true;
			   this->buttonRemove->Click += gcnew System::EventHandler(this, &MyForm::buttonRemove_Click);

			   // buttonCalc (Сума непарних)
			   this->buttonCalc->Location = System::Drawing::Point(240, 160);
			   this->buttonCalc->Name = L"buttonCalc";
			   this->buttonCalc->Size = System::Drawing::Size(160, 40);
			   this->buttonCalc->Text = L"Сума непарних";
			   this->buttonCalc->UseVisualStyleBackColor = true;
			   this->buttonCalc->Click += gcnew System::EventHandler(this, &MyForm::buttonCalc_Click);

			   // MyForm
			   this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			   this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			   this->ClientSize = System::Drawing::Size(450, 350);
			   this->Controls->Add(this->buttonCalc);
			   this->Controls->Add(this->buttonRemove);
			   this->Controls->Add(this->buttonAdd);
			   this->Controls->Add(this->listBoxQueue);
			   this->Controls->Add(this->textBoxSize);
			   this->Controls->Add(this->label1);
			   this->Name = L"MyForm";
			   this->Text = L"Робота з Чергою";
			   this->ResumeLayout(false);
			   this->PerformLayout();
		   }
#pragma endregion

		   // 1. Додати в чергу
	private: System::Void buttonAdd_Click(System::Object^ sender, System::EventArgs^ e) {
		int size;
		try {
			size = Convert::ToInt32(textBoxSize->Text);
		}
		catch (Exception^ ex) { return; }

		if (myQueue->Count < size)
		{
			int val = rand() % 100; // Випадкове число
			myQueue->Enqueue(val);  // Додаємо в чергу (Enqueue)

			// Оновлюємо список на екрані
			listBoxQueue->Items->Add(val.ToString());
		}
		else
		{
			MessageBox::Show("Черга заповнена!", "Увага");
		}
	}

		   // 2. Видалити з черги
	private: System::Void buttonRemove_Click(System::Object^ sender, System::EventArgs^ e) {
		if (myQueue->Count > 0)
		{
			myQueue->Dequeue(); // Видаляємо перший елемент (Dequeue)

			// Оновлюємо список: видаляємо перший рядок
			if (listBoxQueue->Items->Count > 0) {
				listBoxQueue->Items->RemoveAt(0);
			}
		}
		else
		{
			MessageBox::Show("Черга порожня!", "Помилка");
		}
	}

		   // 3. Сума НЕПАРНИХ (Ваше завдання)
	private: System::Void buttonCalc_Click(System::Object^ sender, System::EventArgs^ e) {
		if (myQueue->Count == 0) {
			MessageBox::Show("Черга порожня.", "Помилка");
			return;
		}

		int sum = 0;

		// Проходимо по всіх елементах черги
		for each (int val in myQueue) {
			// Перевіряємо, чи число непарне (залишок від ділення на 2 не дорівнює 0)
			if (val % 2 != 0) {
				sum += val;
			}
		}

		MessageBox::Show("Сума непарних елементів: " + sum, "Результат");
	}
	};
}