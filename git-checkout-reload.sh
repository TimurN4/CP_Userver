#!/bin/bash
# Скрипт для переключения ветки с автоматической перезагрузкой IDE

# Проверяем аргументы
if [ -z "$1" ]; then
    echo "Использование: ./git-checkout-reload.sh <branch-name>"
    echo "Пример: ./git-checkout-reload.sh develop"
    exit 1
fi

BRANCH_NAME=$1

# Переключаемся на ветку
echo "Переключаюсь на ветку: $BRANCH_NAME"
git checkout $BRANCH_NAME

if [ $? -eq 0 ]; then
    echo "✓ Ветка переключена успешно"
    echo ""
    echo "⚠️  ВАЖНО: VS Code/Cursor не обновляет открытые файлы автоматически!"
    echo ""
    echo "Чтобы обновить файлы, выполните одно из действий:"
    echo "  1. Нажмите Ctrl+Shift+P → 'Developer: Reload Window'"
    echo "  2. Или закройте и откройте файлы заново"
    echo "  3. Или используйте встроенную Git-панель IDE для переключения веток"
    echo ""
    echo "💡 СОВЕТ: Используйте встроенную Git-панель IDE (Ctrl+Shift+G) для переключения веток -"
    echo "   файлы будут обновляться автоматически!"
else
    echo "✗ Ошибка при переключении ветки"
    exit 1
fi



