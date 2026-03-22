#pragma once

#include "DiceForm.h"
#include "CharacterForm.h"

namespace DND_Helper_Project
{
    public ref class MainForm : public System::Windows::Forms::Form
    {
    public:
        MainForm(GameService* service)
        {
            this->service = service;
            InitializeComponent();
        }

    protected:
        ~MainForm()
        {
            if (components)
            {
                delete components;
            }
        }

    private:
        GameService* service;
        System::ComponentModel::Container^ components;

        System::Windows::Forms::Label^ titleLabel;
        System::Windows::Forms::Button^ openCharacterButton;
        System::Windows::Forms::Button^ openDiceButton;
        System::Windows::Forms::Button^ exitButton;

    private:
        void InitializeComponent(void)
        {
            this->components = gcnew System::ComponentModel::Container();
            this->titleLabel = gcnew System::Windows::Forms::Label();
            this->openCharacterButton = gcnew System::Windows::Forms::Button();
            this->openDiceButton = gcnew System::Windows::Forms::Button();
            this->exitButton = gcnew System::Windows::Forms::Button();

            this->SuspendLayout();

            // MainForm
            this->Text = L"D&D Helper Project";
            this->ClientSize = System::Drawing::Size(500, 340);
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
            this->BackColor = System::Drawing::Color::FromArgb(30, 20, 15);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox = false;

            // titleLabel
            this->titleLabel->AutoSize = true;
            this->titleLabel->Text = L"D&D Helper Main Menu";
            this->titleLabel->Font = gcnew System::Drawing::Font(
                L"Georgia",
                18,
                System::Drawing::FontStyle::Bold
            );
            this->titleLabel->ForeColor = System::Drawing::Color::Gold;
            this->titleLabel->Location = System::Drawing::Point(100, 40);

            // openCharacterButton
            this->openCharacterButton->Text = L"Open Character Manager";
            this->openCharacterButton->Size = System::Drawing::Size(220, 45);
            this->openCharacterButton->Location = System::Drawing::Point(135, 110);
            this->openCharacterButton->Font = gcnew System::Drawing::Font(
                L"Georgia",
                10,
                System::Drawing::FontStyle::Bold
            );
            this->openCharacterButton->BackColor = System::Drawing::Color::FromArgb(80, 50, 25);
            this->openCharacterButton->ForeColor = System::Drawing::Color::Gold;
            this->openCharacterButton->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->openCharacterButton->FlatAppearance->BorderColor = System::Drawing::Color::Gold;
            this->openCharacterButton->FlatAppearance->BorderSize = 1;
            this->openCharacterButton->Click += gcnew System::EventHandler(this, &MainForm::openCharacterButton_Click);

            // openDiceButton
            this->openDiceButton->Text = L"Open Dice Roller";
            this->openDiceButton->Size = System::Drawing::Size(220, 45);
            this->openDiceButton->Location = System::Drawing::Point(135, 175);
            this->openDiceButton->Font = gcnew System::Drawing::Font(
                L"Georgia",
                10,
                System::Drawing::FontStyle::Bold
            );
            this->openDiceButton->BackColor = System::Drawing::Color::FromArgb(80, 50, 25);
            this->openDiceButton->ForeColor = System::Drawing::Color::Gold;
            this->openDiceButton->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->openDiceButton->FlatAppearance->BorderColor = System::Drawing::Color::Gold;
            this->openDiceButton->FlatAppearance->BorderSize = 1;
            this->openDiceButton->Click += gcnew System::EventHandler(this, &MainForm::openDiceButton_Click);

            // exitButton
            this->exitButton->Text = L"Exit";
            this->exitButton->Size = System::Drawing::Size(220, 45);
            this->exitButton->Location = System::Drawing::Point(135, 240);
            this->exitButton->Font = gcnew System::Drawing::Font(
                L"Georgia",
                10,
                System::Drawing::FontStyle::Bold
            );
            this->exitButton->BackColor = System::Drawing::Color::FromArgb(80, 50, 25);
            this->exitButton->ForeColor = System::Drawing::Color::Gold;
            this->exitButton->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->exitButton->FlatAppearance->BorderColor = System::Drawing::Color::Gold;
            this->exitButton->FlatAppearance->BorderSize = 1;
            this->exitButton->Click += gcnew System::EventHandler(this, &MainForm::exitButton_Click);

            this->Controls->Add(this->titleLabel);
            this->Controls->Add(this->openCharacterButton);
            this->Controls->Add(this->openDiceButton);
            this->Controls->Add(this->exitButton);

            this->ResumeLayout(false);
            this->PerformLayout();
        }

    private:
        System::Void openCharacterButton_Click(System::Object^ sender, System::EventArgs^ e)
        {
            CharacterForm^ form = gcnew CharacterForm(this->service);
            form->ShowDialog();
        }

        System::Void openDiceButton_Click(System::Object^ sender, System::EventArgs^ e)
        {
            DiceForm^ form = gcnew DiceForm(this->service);
            form->ShowDialog();
        }

        System::Void exitButton_Click(System::Object^ sender, System::EventArgs^ e)
        {
            this->Close();
        }
    };
}