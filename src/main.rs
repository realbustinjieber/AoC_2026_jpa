use std::fs::read_to_string;

/*
    Objective: find the three most common IDs and mulitply them.
*/

fn get_input_vec(file_name: &str) -> Vec<u32> {
    return read_to_string("./".to_owned() + file_name)
        .unwrap()
        .lines()
        .map(|line| line.parse().unwrap())
        .collect();
}

fn count_items(list: &Vec<u32>) -> Vec<(&u32, u32)> {
    let mut items: Vec<(&u32, u32)> = Vec::new();
    let mut last_num: Vec<&u32> = Vec::new();

    for num in list {
        if last_num.contains(&num) {
            continue;
        }
        let mut occurences: u32 = 0;
        for b in list {
            if num == b {
                occurences += 1;
            }
        }
        items.push((num, occurences));
        last_num.push(num);
    }
    return items;
}

fn sort_pairs(mut list: Vec<(&u32, u32)>) -> Vec<(&u32, u32)>{
    // sort with insertion-sort
    for i in 1..list.len() {
        let curr: (&u32, u32) = list[i];
        let mut j: usize = i;

        while j > 0 && list[j - 1].1 > curr.1 {
            list[j] = list[j - 1];
            j -= 1;
        }
        list[j] = curr;
    }
    return list;
}

fn get_three_most_common(mut list: Vec<(&u32, u32)>) -> Vec<u32> {
    let list: Vec<(&u32, u32)> = sort_pairs(list);

    // return the last 3 (most often occuring) numbers.
    return list.iter().rev().take(3).copied().map(|tuple| *tuple.0).collect();
}

fn get_three_least_common(mut list: Vec<(&u32, u32)>) -> Vec<u32> {
    let list: Vec<(&u32, u32)> = sort_pairs(list);

    // return the first 3 (least often occuring) numbers.
    return list.iter().take(3).copied().map(|tuple| *tuple.0).collect();
}

fn multiply_common(list: Vec<u32>) -> u32 {
    // hard-coded array-indices, because im lazy asf
    return list[0] * list[1] * list[2];
}

fn part_01(count_vec: Vec<(&u32,u32)>) {
    let most_common_vec: Vec<u32> = get_three_most_common(count_vec.clone());
    println!("3-Most Common: {:?}", most_common_vec);
    println!("Product: {}", multiply_common(most_common_vec.clone()));
}

fn part_02(count_vec: Vec<(&u32,u32)>) {
    let least_common_vec: Vec<u32> = get_three_least_common(count_vec.clone());
    println!("3-Least Common: {:?}", least_common_vec);
    println!("Product: {}", multiply_common(least_common_vec.clone()));
}

fn main() {
    let input_vec: Vec<u32> = get_input_vec("input.txt");
    let count_vec: Vec<(&u32,u32)> = count_items(&input_vec);
    
    
    println!("OG list: {:?}", input_vec);
    println!("Counted: {:?}", count_vec);

    part_01(count_vec.clone());
    part_02(count_vec.clone());
}
