" Подсветка поиска
set hlsearch    " подсвечивать все найденные совпадения
set incsearch   " искать по мере ввода

" Нумерация строк
set number

" Игнорировать регистр, если нет заглавных букв
set ignorecase
set smartcase

" Показывать текущую команду
set showcmd

" Показывать режим (если у вас не используется statusline)
set showmode

" Курсор по режимам
set guicursor=n-v-c:block,i-ci:ver20,r-cr:hor20

" Переключение в Insert mode с русской раскладкой при нажатии Shift + i (заглавная I)
nnoremap <silent> I :setlocal keymap=russian-jcukenwin<CR>i

" Переключение обратно на английскую раскладку при входе в Normal mode
autocmd InsertLeave * :setlocal keymap=

" При запуске Vim переключить системную раскладку на английскую
autocmd VimEnter * call system('switch_layout.exe en')


highlight RussianLine ctermbg=52 guibg=#552222

autocmd InsertEnter * if &l:keymap ==# 'russian-jcukenwin' |
            \ set cursorline |
            \ hi! link CursorLine RussianLine |
            \ endif

autocmd InsertLeave * set nocursorline
