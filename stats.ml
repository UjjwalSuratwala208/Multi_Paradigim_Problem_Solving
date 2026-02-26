(*
  stats.ml
  Input format:
    line 1: n
    line 2: n integers separated by spaces
*)

(* Mean = sum / count (uses fold to avoid mutable state) *)
let mean lst =
  let sum = List.fold_left ( + ) 0 lst in
  (float_of_int sum) /. (float_of_int (List.length lst))

(*
  Median:
  - Sort list (returns a new sorted list; original stays unchanged)
  - If odd length: middle element
  - If even length: average of two middle elements
*)
let median lst =
  let sorted = List.sort compare lst in
  let n = List.length sorted in
  if n mod 2 = 1 then
    float_of_int (List.nth sorted (n / 2))
  else
    let a = List.nth sorted (n / 2 - 1) in
    let b = List.nth sorted (n / 2) in
    (float_of_int (a + b)) /. 2.0

(*
  Mode:
  - Sort list
  - Count runs of repeated values using recursion
  - Return ONE mode (if tie, returns first encountered in sorted order)
*)
let mode lst =
  let sorted = List.sort compare lst in
  match sorted with
  | [] -> failwith "Empty list"
  | h :: t ->
      let rec loop cur count bestVal bestCount rest =
        match rest with
        | [] ->
            (* end: decide if last run is best *)
            if count > bestCount then cur else bestVal
        | x :: xs ->
            if x = cur then
              (* same run continues *)
              loop cur (count + 1) bestVal bestCount xs
            else
              (* run ended; update best if needed, then start new run *)
              let (bestVal, bestCount) =
                if count > bestCount then (cur, count) else (bestVal, bestCount)
              in
              loop x 1 bestVal bestCount xs
      in
      loop h 1 h 1 t

let () =
  (* Read n *)
  let n = read_int () in

  (* Read the next line of numbers *)
  let line = read_line () in

  (* Convert space-separated string into int list *)
  let nums =
    line
    |> String.split_on_char ' '
    |> List.filter (fun s -> s <> "")
    |> List.map int_of_string
  in

  (* Basic input validation *)
  if List.length nums <> n then (
    print_endline "Invalid input count.";
    exit 1
  );

  (* Print results *)
  Printf.printf "Mean: %.2f\n" (mean nums);
  Printf.printf "Median: %.2f\n" (median nums);
  Printf.printf "Mode: %d\n" (mode nums)