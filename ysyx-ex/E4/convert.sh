#!/bin/bash

# 检查是否提供了文件名参数
if [ $# -eq 0 ]; then
    echo "使用方法: $0 <文件名>"
    echo "示例: $0 sum.hex"
    exit 1
fi

input_file="$1"
output_file="${input_file%.*}.bin"  # 将扩展名替换为.bin

# 检查输入文件是否存在
if [ ! -f "$input_file" ]; then
    echo "错误: 文件 '$input_file' 不存在"
    exit 1
fi

# 执行转换命令
tail -n +2 "$input_file" | \
    sed -e 's/.*: //' -e 's/ /\n/g' | \
    sed -e 's/\(..\)\(..\)\(..\)\(..\)/\4 \3 \2 \1/' | \
    xxd -r -p > "$output_file"

echo "转换完成: $input_file -> $output_file"
