#run-clang-tidy -p build -use-color
normal=$(printf "\e[m")
yellow=$(printf "\e[33m")

files=$(find lib -name "*.cpp")
for file in $files
do
	echo "$yellow processing file $file$normal"
	clang-tidy -p build -use-color $file
done
