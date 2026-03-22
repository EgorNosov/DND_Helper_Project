#pragma once

#include "GameService.h"
#include "Item.h"
#include "GameException.h"
#include <string>
#include <vector>
#include <msclr/marshal_cppstd.h>

namespace DND_Helper_Project
{
    public ref class CharacterForm : public System::Windows::Forms::Form
    {
    public:
        CharacterForm(GameService* service)
        {
            this->service = service;
            InitializeComponent();
            LoadCharacters();
            LoadItemsJoin();
        }

    protected:
        ~CharacterForm()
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
        System::Windows::Forms::Label^ nameLabel;
        System::Windows::Forms::Label^ classLabel;
        System::Windows::Forms::Label^ levelLabel;
        System::Windows::Forms::Label^ hpLabel;
        System::Windows::Forms::Label^ acLabel;

        System::Windows::Forms::TextBox^ nameTextBox;
        System::Windows::Forms::ComboBox^ classComboBox;
        System::Windows::Forms::TextBox^ levelTextBox;
        System::Windows::Forms::TextBox^ hpTextBox;
        System::Windows::Forms::TextBox^ acTextBox;

        System::Windows::Forms::Button^ addCharacterButton;
        System::Windows::Forms::Button^ refreshCharactersButton;
        System::Windows::Forms::Button^ closeButton;

        System::Windows::Forms::Label^ charactersLabel;
        System::Windows::Forms::ListBox^ charactersListBox;

        System::Windows::Forms::Label^ selectedIdLabel;
        System::Windows::Forms::TextBox^ selectedIdTextBox;

        System::Windows::Forms::Label^ newLevelLabel;
        System::Windows::Forms::TextBox^ newLevelTextBox;
        System::Windows::Forms::Button^ updateLevelButton;
        System::Windows::Forms::Button^ deleteCharacterButton;

        System::Windows::Forms::Label^ itemSectionLabel;
        System::Windows::Forms::Label^ itemNameLabel;
        System::Windows::Forms::Label^ itemTypeLabel;
        System::Windows::Forms::Label^ itemBonusLabel;
        System::Windows::Forms::Label^ itemWeightLabel;

        System::Windows::Forms::TextBox^ itemNameTextBox;
        System::Windows::Forms::TextBox^ itemTypeTextBox;
        System::Windows::Forms::TextBox^ itemBonusTextBox;
        System::Windows::Forms::TextBox^ itemWeightTextBox;

        System::Windows::Forms::Button^ addItemButton;
        System::Windows::Forms::Button^ refreshItemsButton;

        System::Windows::Forms::Label^ itemsJoinLabel;
        System::Windows::Forms::ListBox^ itemsJoinListBox;

    private:
        void InitializeComponent(void)
        {
            this->components = gcnew System::ComponentModel::Container();

            this->titleLabel = gcnew System::Windows::Forms::Label();
            this->nameLabel = gcnew System::Windows::Forms::Label();
            this->classLabel = gcnew System::Windows::Forms::Label();
            this->levelLabel = gcnew System::Windows::Forms::Label();
            this->hpLabel = gcnew System::Windows::Forms::Label();
            this->acLabel = gcnew System::Windows::Forms::Label();

            this->nameTextBox = gcnew System::Windows::Forms::TextBox();
            this->classComboBox = gcnew System::Windows::Forms::ComboBox();
            this->levelTextBox = gcnew System::Windows::Forms::TextBox();
            this->hpTextBox = gcnew System::Windows::Forms::TextBox();
            this->acTextBox = gcnew System::Windows::Forms::TextBox();

            this->addCharacterButton = gcnew System::Windows::Forms::Button();
            this->refreshCharactersButton = gcnew System::Windows::Forms::Button();
            this->closeButton = gcnew System::Windows::Forms::Button();

            this->charactersLabel = gcnew System::Windows::Forms::Label();
            this->charactersListBox = gcnew System::Windows::Forms::ListBox();

            this->selectedIdLabel = gcnew System::Windows::Forms::Label();
            this->selectedIdTextBox = gcnew System::Windows::Forms::TextBox();

            this->newLevelLabel = gcnew System::Windows::Forms::Label();
            this->newLevelTextBox = gcnew System::Windows::Forms::TextBox();
            this->updateLevelButton = gcnew System::Windows::Forms::Button();
            this->deleteCharacterButton = gcnew System::Windows::Forms::Button();

            this->itemSectionLabel = gcnew System::Windows::Forms::Label();
            this->itemNameLabel = gcnew System::Windows::Forms::Label();
            this->itemTypeLabel = gcnew System::Windows::Forms::Label();
            this->itemBonusLabel = gcnew System::Windows::Forms::Label();
            this->itemWeightLabel = gcnew System::Windows::Forms::Label();

            this->itemNameTextBox = gcnew System::Windows::Forms::TextBox();
            this->itemTypeTextBox = gcnew System::Windows::Forms::TextBox();
            this->itemBonusTextBox = gcnew System::Windows::Forms::TextBox();
            this->itemWeightTextBox = gcnew System::Windows::Forms::TextBox();

            this->addItemButton = gcnew System::Windows::Forms::Button();
            this->refreshItemsButton = gcnew System::Windows::Forms::Button();

            this->itemsJoinLabel = gcnew System::Windows::Forms::Label();
            this->itemsJoinListBox = gcnew System::Windows::Forms::ListBox();

            this->SuspendLayout();

            // Form
            this->Text = L"Character Manager";
            this->ClientSize = System::Drawing::Size(1180, 680);
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
            this->BackColor = System::Drawing::Color::FromArgb(30, 20, 15);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox = false;

            // titleLabel
            this->titleLabel->AutoSize = true;
            this->titleLabel->Text = L"Character Manager";
            this->titleLabel->Font = gcnew System::Drawing::Font(
                L"Georgia", 18, System::Drawing::FontStyle::Bold
            );
            this->titleLabel->ForeColor = System::Drawing::Color::Gold;
            this->titleLabel->Location = System::Drawing::Point(30, 20);

            // left form labels
            this->nameLabel->AutoSize = true;
            this->nameLabel->Text = L"Name";
            this->nameLabel->ForeColor = System::Drawing::Color::White;
            this->nameLabel->Location = System::Drawing::Point(35, 80);

            this->classLabel->AutoSize = true;
            this->classLabel->Text = L"Class";
            this->classLabel->ForeColor = System::Drawing::Color::White;
            this->classLabel->Location = System::Drawing::Point(35, 125);

            this->levelLabel->AutoSize = true;
            this->levelLabel->Text = L"Level";
            this->levelLabel->ForeColor = System::Drawing::Color::White;
            this->levelLabel->Location = System::Drawing::Point(35, 170);

            this->hpLabel->AutoSize = true;
            this->hpLabel->Text = L"HP";
            this->hpLabel->ForeColor = System::Drawing::Color::White;
            this->hpLabel->Location = System::Drawing::Point(35, 215);

            this->acLabel->AutoSize = true;
            this->acLabel->Text = L"Armor Class";
            this->acLabel->ForeColor = System::Drawing::Color::White;
            this->acLabel->Location = System::Drawing::Point(35, 260);

            // input controls
            this->nameTextBox->Location = System::Drawing::Point(145, 77);
            this->nameTextBox->Size = System::Drawing::Size(220, 22);

            this->classComboBox->Location = System::Drawing::Point(145, 122);
            this->classComboBox->Size = System::Drawing::Size(220, 24);
            this->classComboBox->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
            this->classComboBox->Items->Add(L"Warrior");
            this->classComboBox->Items->Add(L"Wizard");
            this->classComboBox->SelectedIndex = 0;

            this->levelTextBox->Location = System::Drawing::Point(145, 167);
            this->levelTextBox->Size = System::Drawing::Size(220, 22);

            this->hpTextBox->Location = System::Drawing::Point(145, 212);
            this->hpTextBox->Size = System::Drawing::Size(220, 22);

            this->acTextBox->Location = System::Drawing::Point(145, 257);
            this->acTextBox->Size = System::Drawing::Size(220, 22);

            // buttons top left
            this->addCharacterButton->Text = L"Add Character";
            this->addCharacterButton->Size = System::Drawing::Size(160, 40);
            this->addCharacterButton->Location = System::Drawing::Point(40, 315);
            this->addCharacterButton->Font = gcnew System::Drawing::Font(
                L"Georgia", 10, System::Drawing::FontStyle::Bold
            );
            this->addCharacterButton->BackColor = System::Drawing::Color::FromArgb(80, 50, 25);
            this->addCharacterButton->ForeColor = System::Drawing::Color::Gold;
            this->addCharacterButton->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->addCharacterButton->FlatAppearance->BorderColor = System::Drawing::Color::Gold;
            this->addCharacterButton->FlatAppearance->BorderSize = 1;
            this->addCharacterButton->Click += gcnew System::EventHandler(this, &CharacterForm::addCharacterButton_Click);

            this->refreshCharactersButton->Text = L"Refresh Characters";
            this->refreshCharactersButton->Size = System::Drawing::Size(160, 40);
            this->refreshCharactersButton->Location = System::Drawing::Point(215, 315);
            this->refreshCharactersButton->Font = gcnew System::Drawing::Font(
                L"Georgia", 10, System::Drawing::FontStyle::Bold
            );
            this->refreshCharactersButton->BackColor = System::Drawing::Color::FromArgb(80, 50, 25);
            this->refreshCharactersButton->ForeColor = System::Drawing::Color::Gold;
            this->refreshCharactersButton->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->refreshCharactersButton->FlatAppearance->BorderColor = System::Drawing::Color::Gold;
            this->refreshCharactersButton->FlatAppearance->BorderSize = 1;
            this->refreshCharactersButton->Click += gcnew System::EventHandler(this, &CharacterForm::refreshCharactersButton_Click);

            this->closeButton->Text = L"Close";
            this->closeButton->Size = System::Drawing::Size(335, 40);
            this->closeButton->Location = System::Drawing::Point(40, 610);
            this->closeButton->Font = gcnew System::Drawing::Font(
                L"Georgia", 10, System::Drawing::FontStyle::Bold
            );
            this->closeButton->BackColor = System::Drawing::Color::FromArgb(80, 50, 25);
            this->closeButton->ForeColor = System::Drawing::Color::Gold;
            this->closeButton->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->closeButton->FlatAppearance->BorderColor = System::Drawing::Color::Gold;
            this->closeButton->FlatAppearance->BorderSize = 1;
            this->closeButton->Click += gcnew System::EventHandler(this, &CharacterForm::closeButton_Click);

            // characters section
            this->charactersLabel->AutoSize = true;
            this->charactersLabel->Text = L"Characters";
            this->charactersLabel->Font = gcnew System::Drawing::Font(
                L"Georgia", 12, System::Drawing::FontStyle::Bold
            );
            this->charactersLabel->ForeColor = System::Drawing::Color::White;
            this->charactersLabel->Location = System::Drawing::Point(430, 55);

            this->charactersListBox->Location = System::Drawing::Point(435, 85);
            this->charactersListBox->Size = System::Drawing::Size(700, 190);
            this->charactersListBox->BackColor = System::Drawing::Color::FromArgb(55, 35, 28);
            this->charactersListBox->ForeColor = System::Drawing::Color::White;
            this->charactersListBox->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            this->charactersListBox->Font = gcnew System::Drawing::Font(
                L"Consolas", 10, System::Drawing::FontStyle::Regular
            );

            // selected id + update/delete
            this->selectedIdLabel->AutoSize = true;
            this->selectedIdLabel->Text = L"Character ID";
            this->selectedIdLabel->ForeColor = System::Drawing::Color::White;
            this->selectedIdLabel->Location = System::Drawing::Point(435, 305);

            this->selectedIdTextBox->Location = System::Drawing::Point(540, 302);
            this->selectedIdTextBox->Size = System::Drawing::Size(120, 22);

            this->newLevelLabel->AutoSize = true;
            this->newLevelLabel->Text = L"New Level";
            this->newLevelLabel->ForeColor = System::Drawing::Color::White;
            this->newLevelLabel->Location = System::Drawing::Point(690, 305);

            this->newLevelTextBox->Location = System::Drawing::Point(775, 302);
            this->newLevelTextBox->Size = System::Drawing::Size(120, 22);

            this->updateLevelButton->Text = L"Update Level";
            this->updateLevelButton->Size = System::Drawing::Size(130, 35);
            this->updateLevelButton->Location = System::Drawing::Point(925, 295);
            this->updateLevelButton->Font = gcnew System::Drawing::Font(
                L"Georgia", 9, System::Drawing::FontStyle::Bold
            );
            this->updateLevelButton->BackColor = System::Drawing::Color::FromArgb(80, 50, 25);
            this->updateLevelButton->ForeColor = System::Drawing::Color::Gold;
            this->updateLevelButton->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->updateLevelButton->FlatAppearance->BorderColor = System::Drawing::Color::Gold;
            this->updateLevelButton->FlatAppearance->BorderSize = 1;
            this->updateLevelButton->Click += gcnew System::EventHandler(this, &CharacterForm::updateLevelButton_Click);

            this->deleteCharacterButton->Text = L"Delete Character";
            this->deleteCharacterButton->Size = System::Drawing::Size(160, 35);
            this->deleteCharacterButton->Location = System::Drawing::Point(975, 340);
            this->deleteCharacterButton->Font = gcnew System::Drawing::Font(
                L"Georgia", 9, System::Drawing::FontStyle::Bold
            );
            this->deleteCharacterButton->BackColor = System::Drawing::Color::FromArgb(80, 50, 25);
            this->deleteCharacterButton->ForeColor = System::Drawing::Color::Gold;
            this->deleteCharacterButton->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->deleteCharacterButton->FlatAppearance->BorderColor = System::Drawing::Color::Gold;
            this->deleteCharacterButton->FlatAppearance->BorderSize = 1;
            this->deleteCharacterButton->Click += gcnew System::EventHandler(this, &CharacterForm::deleteCharacterButton_Click);

            // item section
            this->itemSectionLabel->AutoSize = true;
            this->itemSectionLabel->Text = L"Add Item To Character";
            this->itemSectionLabel->Font = gcnew System::Drawing::Font(
                L"Georgia", 12, System::Drawing::FontStyle::Bold
            );
            this->itemSectionLabel->ForeColor = System::Drawing::Color::White;
            this->itemSectionLabel->Location = System::Drawing::Point(35, 395);

            this->itemNameLabel->AutoSize = true;
            this->itemNameLabel->Text = L"Item Name";
            this->itemNameLabel->ForeColor = System::Drawing::Color::White;
            this->itemNameLabel->Location = System::Drawing::Point(35, 440);

            this->itemTypeLabel->AutoSize = true;
            this->itemTypeLabel->Text = L"Item Type";
            this->itemTypeLabel->ForeColor = System::Drawing::Color::White;
            this->itemTypeLabel->Location = System::Drawing::Point(35, 475);

            this->itemBonusLabel->AutoSize = true;
            this->itemBonusLabel->Text = L"Bonus";
            this->itemBonusLabel->ForeColor = System::Drawing::Color::White;
            this->itemBonusLabel->Location = System::Drawing::Point(35, 510);

            this->itemWeightLabel->AutoSize = true;
            this->itemWeightLabel->Text = L"Weight";
            this->itemWeightLabel->ForeColor = System::Drawing::Color::White;
            this->itemWeightLabel->Location = System::Drawing::Point(35, 545);

            this->itemNameTextBox->Location = System::Drawing::Point(145, 437);
            this->itemNameTextBox->Size = System::Drawing::Size(220, 22);

            this->itemTypeTextBox->Location = System::Drawing::Point(145, 472);
            this->itemTypeTextBox->Size = System::Drawing::Size(220, 22);

            this->itemBonusTextBox->Location = System::Drawing::Point(145, 507);
            this->itemBonusTextBox->Size = System::Drawing::Size(220, 22);

            this->itemWeightTextBox->Location = System::Drawing::Point(145, 542);
            this->itemWeightTextBox->Size = System::Drawing::Size(220, 22);

            this->addItemButton->Text = L"Add Item";
            this->addItemButton->Size = System::Drawing::Size(160, 38);
            this->addItemButton->Location = System::Drawing::Point(435, 430);
            this->addItemButton->Font = gcnew System::Drawing::Font(
                L"Georgia", 9, System::Drawing::FontStyle::Bold
            );
            this->addItemButton->BackColor = System::Drawing::Color::FromArgb(80, 50, 25);
            this->addItemButton->ForeColor = System::Drawing::Color::Gold;
            this->addItemButton->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->addItemButton->FlatAppearance->BorderColor = System::Drawing::Color::Gold;
            this->addItemButton->FlatAppearance->BorderSize = 1;
            this->addItemButton->Click += gcnew System::EventHandler(this, &CharacterForm::addItemButton_Click);

            this->refreshItemsButton->Text = L"Refresh Items";
            this->refreshItemsButton->Size = System::Drawing::Size(160, 38);
            this->refreshItemsButton->Location = System::Drawing::Point(435, 480);
            this->refreshItemsButton->Font = gcnew System::Drawing::Font(
                L"Georgia", 9, System::Drawing::FontStyle::Bold
            );
            this->refreshItemsButton->BackColor = System::Drawing::Color::FromArgb(80, 50, 25);
            this->refreshItemsButton->ForeColor = System::Drawing::Color::Gold;
            this->refreshItemsButton->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->refreshItemsButton->FlatAppearance->BorderColor = System::Drawing::Color::Gold;
            this->refreshItemsButton->FlatAppearance->BorderSize = 1;
            this->refreshItemsButton->Click += gcnew System::EventHandler(this, &CharacterForm::refreshItemsButton_Click);

            // items join view
            this->itemsJoinLabel->AutoSize = true;
            this->itemsJoinLabel->Text = L"Character Items (JOIN)";
            this->itemsJoinLabel->Font = gcnew System::Drawing::Font(
                L"Georgia", 12, System::Drawing::FontStyle::Bold
            );
            this->itemsJoinLabel->ForeColor = System::Drawing::Color::White;
            this->itemsJoinLabel->Location = System::Drawing::Point(640, 395);

            this->itemsJoinListBox->Location = System::Drawing::Point(645, 425);
            this->itemsJoinListBox->Size = System::Drawing::Size(490, 190);
            this->itemsJoinListBox->BackColor = System::Drawing::Color::FromArgb(55, 35, 28);
            this->itemsJoinListBox->ForeColor = System::Drawing::Color::White;
            this->itemsJoinListBox->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            this->itemsJoinListBox->Font = gcnew System::Drawing::Font(
                L"Consolas", 10, System::Drawing::FontStyle::Regular
            );

            this->Controls->Add(this->titleLabel);

            this->Controls->Add(this->nameLabel);
            this->Controls->Add(this->classLabel);
            this->Controls->Add(this->levelLabel);
            this->Controls->Add(this->hpLabel);
            this->Controls->Add(this->acLabel);

            this->Controls->Add(this->nameTextBox);
            this->Controls->Add(this->classComboBox);
            this->Controls->Add(this->levelTextBox);
            this->Controls->Add(this->hpTextBox);
            this->Controls->Add(this->acTextBox);

            this->Controls->Add(this->addCharacterButton);
            this->Controls->Add(this->refreshCharactersButton);
            this->Controls->Add(this->closeButton);

            this->Controls->Add(this->charactersLabel);
            this->Controls->Add(this->charactersListBox);

            this->Controls->Add(this->selectedIdLabel);
            this->Controls->Add(this->selectedIdTextBox);
            this->Controls->Add(this->newLevelLabel);
            this->Controls->Add(this->newLevelTextBox);
            this->Controls->Add(this->updateLevelButton);
            this->Controls->Add(this->deleteCharacterButton);

            this->Controls->Add(this->itemSectionLabel);
            this->Controls->Add(this->itemNameLabel);
            this->Controls->Add(this->itemTypeLabel);
            this->Controls->Add(this->itemBonusLabel);
            this->Controls->Add(this->itemWeightLabel);

            this->Controls->Add(this->itemNameTextBox);
            this->Controls->Add(this->itemTypeTextBox);
            this->Controls->Add(this->itemBonusTextBox);
            this->Controls->Add(this->itemWeightTextBox);

            this->Controls->Add(this->addItemButton);
            this->Controls->Add(this->refreshItemsButton);

            this->Controls->Add(this->itemsJoinLabel);
            this->Controls->Add(this->itemsJoinListBox);

            this->ResumeLayout(false);
            this->PerformLayout();
        }

    private:
        bool TryReadInt(System::Windows::Forms::TextBox^ textBox, int% value)
        {
            return System::Int32::TryParse(textBox->Text, value);
        }

        bool TryReadDouble(System::Windows::Forms::TextBox^ textBox, double% value)
        {
            return System::Double::TryParse(textBox->Text, value);
        }

        void LoadCharacters()
        {
            try
            {
                this->charactersListBox->Items->Clear();
                std::vector<std::string> characters = this->service->GetAllCharacters();

                for (int i = 0; i < (int)characters.size(); i++)
                {
                    this->charactersListBox->Items->Add(gcnew System::String(characters[i].c_str()));
                }
            }
            catch (...)
            {
                System::Windows::Forms::MessageBox::Show(
                    L"Failed to load characters.",
                    L"Error",
                    System::Windows::Forms::MessageBoxButtons::OK,
                    System::Windows::Forms::MessageBoxIcon::Error
                );
            }
        }

        void LoadItemsJoin()
        {
            try
            {
                this->itemsJoinListBox->Items->Clear();
                std::vector<std::string> items = this->service->GetCharacterItemsJoin();

                for (int i = 0; i < (int)items.size(); i++)
                {
                    this->itemsJoinListBox->Items->Add(gcnew System::String(items[i].c_str()));
                }
            }
            catch (...)
            {
                System::Windows::Forms::MessageBox::Show(
                    L"Failed to load items.",
                    L"Error",
                    System::Windows::Forms::MessageBoxButtons::OK,
                    System::Windows::Forms::MessageBoxIcon::Error
                );
            }
        }

    private:
        System::Void addCharacterButton_Click(System::Object^ sender, System::EventArgs^ e)
        {
            if (System::String::IsNullOrWhiteSpace(this->nameTextBox->Text))
            {
                System::Windows::Forms::MessageBox::Show(L"Enter character name.");
                return;
            }

            int level;
            int hp;
            int ac;

            if (!TryReadInt(this->levelTextBox, level) || level <= 0)
            {
                System::Windows::Forms::MessageBox::Show(L"Enter valid level.");
                return;
            }

            if (!TryReadInt(this->hpTextBox, hp) || hp <= 0)
            {
                System::Windows::Forms::MessageBox::Show(L"Enter valid HP.");
                return;
            }

            if (!TryReadInt(this->acTextBox, ac) || ac <= 0)
            {
                System::Windows::Forms::MessageBox::Show(L"Enter valid Armor Class.");
                return;
            }

            std::string name = msclr::interop::marshal_as<std::string>(this->nameTextBox->Text);
            std::string classType = msclr::interop::marshal_as<std::string>(this->classComboBox->SelectedItem->ToString());

            try
            {
                this->service->AddCharacter(name, classType, level, hp, ac);
                LoadCharacters();

                this->nameTextBox->Text = L"";
                this->levelTextBox->Text = L"";
                this->hpTextBox->Text = L"";
                this->acTextBox->Text = L"";
            }
            catch (GameException& ex)
            {
                System::Windows::Forms::MessageBox::Show(gcnew System::String(ex.what()));
            }
            catch (...)
            {
                System::Windows::Forms::MessageBox::Show(L"Failed to add character.");
            }
        }

    private:
        System::Void refreshCharactersButton_Click(System::Object^ sender, System::EventArgs^ e)
        {
            LoadCharacters();
        }

    private:
        System::Void updateLevelButton_Click(System::Object^ sender, System::EventArgs^ e)
        {
            int id;
            int newLevel;

            if (!TryReadInt(this->selectedIdTextBox, id) || id <= 0)
            {
                System::Windows::Forms::MessageBox::Show(L"Enter valid character ID.");
                return;
            }

            if (!TryReadInt(this->newLevelTextBox, newLevel) || newLevel <= 0)
            {
                System::Windows::Forms::MessageBox::Show(L"Enter valid new level.");
                return;
            }

            try
            {
                this->service->UpdateCharacterLevel(id, newLevel);
                LoadCharacters();
            }
            catch (...)
            {
                System::Windows::Forms::MessageBox::Show(L"Failed to update level.");
            }
        }

    private:
        System::Void deleteCharacterButton_Click(System::Object^ sender, System::EventArgs^ e)
        {
            int id;

            if (!TryReadInt(this->selectedIdTextBox, id) || id <= 0)
            {
                System::Windows::Forms::MessageBox::Show(L"Enter valid character ID.");
                return;
            }

            try
            {
                this->service->DeleteCharacter(id);
                LoadCharacters();
                LoadItemsJoin();
            }
            catch (...)
            {
                System::Windows::Forms::MessageBox::Show(L"Failed to delete character.");
            }
        }

    private:
        System::Void addItemButton_Click(System::Object^ sender, System::EventArgs^ e)
        {
            int characterId;
            int bonus;
            double weight;

            if (!TryReadInt(this->selectedIdTextBox, characterId) || characterId <= 0)
            {
                System::Windows::Forms::MessageBox::Show(L"Enter valid character ID.");
                return;
            }

            if (System::String::IsNullOrWhiteSpace(this->itemNameTextBox->Text) ||
                System::String::IsNullOrWhiteSpace(this->itemTypeTextBox->Text))
            {
                System::Windows::Forms::MessageBox::Show(L"Enter item name and type.");
                return;
            }

            if (!TryReadInt(this->itemBonusTextBox, bonus))
            {
                System::Windows::Forms::MessageBox::Show(L"Enter valid item bonus.");
                return;
            }

            if (!TryReadDouble(this->itemWeightTextBox, weight) || weight < 0)
            {
                System::Windows::Forms::MessageBox::Show(L"Enter valid item weight.");
                return;
            }

            std::string itemName = msclr::interop::marshal_as<std::string>(this->itemNameTextBox->Text);
            std::string itemType = msclr::interop::marshal_as<std::string>(this->itemTypeTextBox->Text);

            try
            {
                Item item(0, itemName, itemType, bonus, weight);
                this->service->AddItemToCharacter(characterId, item);
                LoadItemsJoin();

                this->itemNameTextBox->Text = L"";
                this->itemTypeTextBox->Text = L"";
                this->itemBonusTextBox->Text = L"";
                this->itemWeightTextBox->Text = L"";
            }
            catch (GameException& ex)
            {
                System::Windows::Forms::MessageBox::Show(gcnew System::String(ex.what()));
            }
            catch (...)
            {
                System::Windows::Forms::MessageBox::Show(L"Failed to add item.");
            }
        }

    private:
        System::Void refreshItemsButton_Click(System::Object^ sender, System::EventArgs^ e)
        {
            LoadItemsJoin();
        }

    private:
        System::Void closeButton_Click(System::Object^ sender, System::EventArgs^ e)
        {
            this->Close();
        }
    };
}