# Template

| Field             | Description |
| :---------------- | :---------- |
| **Namespace**     |             |
| **Header**        |             |
| **Parameters**    |             |
| **Description**   |             |
| **Precondition**  |             |
| **Postcondition** |             |
| **Exceptions**    |             |
| **Returns**       |             |

------------------------------------------------------------------------

# manipulation

## functions

### next_combination_without_repetition_unchecked

| Field             | Description |
| :---------------- | :---------- |
| **Namespace**     | `cpp_tools::manipulation::functions` |
| **Header**        | `next_combination_without_repetition_unchecked(...)` |
| **Parameters**    | Depends on the provided overload. |
| **Description**   | Generates the next combination without repetition without performing boundary or validity checks. |
| **Precondition**  | The supplied range and combination state must satisfy the requirements of the selected overload. |
| **Postcondition** | The combination is advanced to the next valid combination when one exists. |
| **Returns**       | Depends on the provided overload. |


### trim

| Field             | Description |
| :---------------- | :---------- |
| **Namespace**     | `cpp_tools::manipulation::functions` |
| **Header**        | `void trim(std::string& s)` |
| **Parameters**    | `s` — String to be trimmed. |
| **Description**   | Removes leading and trailing whitespace characters from the string. |
| **Precondition**  | `s` must be a valid `std::string`. |
| **Postcondition** | Leading and trailing whitespace characters are removed from `s`. If `s` contains only whitespace characters, it becomes empty. |
| **Returns**       | None. |


### trim_left

| Field             | Description |
| :---------------- | :---------- |
| **Namespace**     | `cpp_tools::manipulation::functions` |
| **Header**        | `void trim_left(std::string& s)` |
| **Parameters**    | `s` — String from which leading whitespace characters are removed. |
| **Description**   | Removes leading whitespace characters from the string. |
| **Precondition**  | `s` must be a valid `std::string`. |
| **Postcondition** | Leading whitespace characters are removed from `s`. If it contains only whitespace characters, it becomes empty. |
| **Returns**       | None. |


### trim_right

| Field             | Description |
| :---------------- | :---------- |
| **Namespace**     | `cpp_tools::manipulation::functions` |
| **Header**        | `void trim_right(std::string& s)` |
| **Parameters**    | `s` — String from which trailing whitespace characters are removed. |
| **Description**   | Removes trailing whitespace characters from the string. |
| **Precondition**  | `s` must be a valid `std::string`. |
| **Postcondition** | Trailing whitespace characters are removed from `s`. If it contains only whitespace characters, it becomes empty. |
| **Returns**       | None. |


### unquote

| Field             | Description |
| :---------------- | :---------- |
| **Namespace**     | `cpp_tools::manipulation::functions` |
| **Header**        | `void unquote(std::string& s)` |
| **Parameters**    | `s` — String from which surrounding double quotation marks are removed. |
| **Description**   | Removes surrounding double quotation marks from the string when both the first and last characters are double quotation marks. |
| **Precondition**  | `s` must be a valid `std::string`. |
| **Postcondition** | The surrounding double quotation marks are removed from `s` when the string contains at least two characters and both boundary characters are double quotation marks. |
| **Returns**       | None. |

------------------------------------------------------------------------

# calculation

## functions

### value_width

| Field             | Description |
| :---------------- | :---------- |
| **Namespace**     | `cpp_tools::calculation::functions` |
| **Header**        | `value_width(const T& value)` |
| **Parameters**    | `value` — Value whose formatted output width is to be determined. |
| **Description**   | Determines the character width of a value by formatting it through `std::ostringstream` and measuring the resulting string length. |
| **Precondition**  | `T` must support stream insertion through `operator<<`. |
| **Postcondition** | The input value remains unchanged, and the returned width equals the number of characters in its stream-formatted representation. |
| **Returns**       | The number of characters in the formatted representation of `value`. |


### get_dot

| Field             | Description |
| :---------------- | :---------- |
| **Namespace**     | `cpp_tools::calculation::functions` |
| **Header**        | `get_dot(const T1& vector_a, const Ts&... rest)` |
| **Parameters**    | `vector_a` — First vector or vector-like object.<br>`rest` — Additional vectors or vector-like objects participating in the dot product. |
| **Description**   | Computes the generalized dot product of multiple vectors by multiplying corresponding elements and summing the resulting products. |
| **Precondition**  | All provided vectors must have the same size and be supported by `cpp_tools::retrieval::functions::size` and `cpp_tools::retrieval::functions::get`. |
| **Postcondition** | The input vectors remain unchanged. The corresponding elements are multiplied together and accumulated into the result. |
| **Returns**       | The accumulated dot product result. |


### get_matrix_multiply_matrix

| Field             | Description |
| :---------------- | :---------- |
| **Namespace**     | `cpp_tools::calculation::functions` |
| **Header**        | `get_matrix_multiply_matrix(const MatA& A, const MatB& B)`<br>`get_matrix_multiply_matrix<MatC>(const MatA& A, const MatB& B)` |
| **Parameters**    | `A` — First matrix participating in the multiplication.<br>`B` — Second matrix participating in the multiplication. |
| **Description**   | Computes the matrix product of two two-dimensional matrices using standard matrix multiplication. The result type is inferred from the input matrix types by default or can be explicitly specified through the template parameter `MatC`. |
| **Precondition**  | Both inputs must be supported two-dimensional matrix containers. Both matrices must be non-empty, each row must have a consistent number of columns, and the number of columns in `A` must equal the number of rows in `B`. The result matrix type, if explicitly specified, must be supported by the implementation and have compatible dimensions. |
| **Postcondition** | The input matrices remain unchanged. The resulting matrix contains the matrix product of `A` and `B`, with dimensions equal to the number of rows in `A` and the number of columns in `B`. |
| **Returns**       | The resulting matrix containing the product of `A` and `B`. |


### get_sum

| Field             | Description |
| :---------------- | :---------- |
| **Namespace**     | `cpp_tools::calculation::functions` |
| **Header**        | `get_sum(const First& first, const Rest&... rest)` |
| **Parameters**    | `first` — First value or container participating in the sum.<br>`rest` — Additional values or containers participating in the sum. |
| **Description**   | Computes the sum of all scalar elements contained in one or more values or recursively nested containers. Each provided argument may have a different container dimension. |
| **Precondition**  | Each argument must be supported by `cpp_tools::execution::functions::for_each`. The deepest scalar elements must support addition with the result type through `operator+=`. |
| **Postcondition** | All scalar elements contained in every provided argument are accumulated into a single result. The input arguments remain unchanged. |
| **Returns**       | The accumulated sum using the deepest scalar element type of the first argument. |


### matrix_multiply_matrix

| Field             | Description |
| :---------------- | :---------- |
| **Namespace**     | `cpp_tools::calculation::functions` |
| **Header**        | `matrix_multiply_matrix(const MatA& A, const MatB& B, MatC& C_result)` |
| **Parameters**    | `A` — First matrix participating in the multiplication.<br>`B` — Second matrix participating in the multiplication.<br>`C_result` — Pre-allocated matrix used to store the multiplication result. |
| **Description**   | Multiplies two two-dimensional matrices using standard matrix multiplication and stores the result in the caller-provided output matrix. Existing values in the output matrix are cleared before the multiplication is performed. |
| **Precondition**  | `A`, `B`, and `C_result` must be supported matrix containers. All matrices must be non-empty, and their rows must have consistent column counts. The number of columns in `A` must equal the number of rows in `B`. `C_result` must have the same number of rows as `A` and the same number of columns as `B`. |
| **Postcondition** | The input matrices `A` and `B` remain unchanged. `C_result` contains the product of `A` and `B`, replacing its previous element values. |
| **Returns**       | None. The result is written to `C_result`. |

------------------------------------------------------------------------

# conversion

## functions

### hex_char_to_int

| Field             | Description |
| :---------------- | :---------- |
| **Namespace**     | `cpp_tools::conversion::functions` |
| **Header**        | `constexpr int hex_char_to_int(char c)` |
| **Parameters**    | `c` — The hexadecimal character to convert. |
| **Description**   | Converts a hexadecimal character into its corresponding integer value. Supports numeric characters (0–9) and both lowercase (a–f) and uppercase (A–F) alphabetic characters. |
| **Precondition**  | None. |
| **Postcondition** | No external state is modified. |
| **Exceptions**    | None. |
| **Returns**       | The corresponding integer value in the range `[0, 15]` if `c` is a valid hexadecimal character; otherwise, `-1`. |


------------------------------------------------------------------------

# retrieval

## functions

### get

| Field             | Description |
| :---------------- | :---------- |
| **Namespace**     | `cpp_tools::retrieval::functions` |
| **Header**        | `get(...)` |
| **Parameters**    | Depends on the provided overload. |
| **Description**   | Retrieves an element from the specified container or container-like object. |
| **Precondition**  | The specified index or key must be valid for the provided container. |
| **Postcondition** | The requested element is returned without modifying the container. |
| **Returns**       | The element corresponding to the specified index or key. |


### size

| Field             | Description |
| :---------------- | :---------- |
| **Namespace**     | `cpp_tools::retrieval::functions` |
| **Header**        | `size(...)` |
| **Parameters**    | Depends on the provided overload. |
| **Description**   | Determines the number of elements contained in the specified container or container-like object. |
| **Precondition**  | The provided object must be supported by an applicable `size` overload. |
| **Postcondition** | The original object remains unchanged. |
| **Returns**       | The number of elements contained in the specified object. |

### read_file

| Field             | Description |
| :---------------- | :---------- |
| **Namespace**     | `cpp_tools::retrieval::functions` |
| **Header**        | `bool read_file(const std::filesystem::path& path, std::string& content)` |
| **Parameters**    | `path` — The path of the file to read.<br>`content` — The string used to store the file content. |
| **Description**   | Reads the entire content of a file in binary mode using a fixed-size buffer. Checks the file opening and reading status before updating the output string. |
| **Precondition**  | None. |
| **Postcondition** | 1. If the file is successfully read, `content` contains the entire file content.<br>2. If the operation fails, `content` remains unchanged. |
| **Exceptions**    | May throw `std::bad_alloc` or `std::length_error` during memory allocation. |
| **Returns**       | `true` if the entire file is successfully read; otherwise, `false`. |

### read_file_unchecked

| Field             | Description |
| :---------------- | :---------- |
| **Namespace**     | `cpp_tools::retrieval::functions` |
| **Header**        | `std::string read_file_unchecked(const std::filesystem::path& path)` |
| **Parameters**    | `path` — The path of the file to read. |
| **Description**   | Reads the entire content of a file in binary mode using a fixed-size buffer without explicitly checking the file opening or reading status. |
| **Precondition**  | 1. The specified file must exist and be readable.<br>2. The file must be readable from beginning to end without errors. |
| **Postcondition** | No external state is modified. |
| **Exceptions**    | May throw `std::bad_alloc` or `std::length_error` during memory allocation. |
| **Returns**       | A string containing the entire file content. |

### read_file_lines

| Field             | Description |
| :---------------- | :---------- |
| **Namespace**     | `cpp_tools::retrieval::functions` |
| **Header**        | `read_file_lines(...)` |
| **Parameters**    | Depends on the provided overload. |
| **Description**   | Reads the contents of a text file line by line. |
| **Precondition**  | The specified file must be accessible for reading. |
| **Postcondition** | The file contents are read without modifying the source file. |
| **Returns**       | The lines read from the specified file. |

## traits

### container_traits

| Field             | Description |
| :---------------- | :---------- |
| **Namespace**     | `cpp_tools::retrieval::traits` |
| **Header**        | `container_traits<T>` |
| **Parameters**    | `T` — Container type to be inspected. |
| **Description**   | Provides compile-time information describing properties of a supported container type. |
| **Precondition**  | `T` must be a supported container type. |
| **Postcondition** | The corresponding container properties are available through the trait. |
| **Returns**       | None. |


### deep_value_type

| Field             | Description |
| :---------------- | :---------- |
| **Namespace**     | `cpp_tools::retrieval::traits` |
| **Header**        | `deep_value_type<T>` |
| **Parameters**    | `T` — Value or container type whose deepest scalar element type is to be determined. |
| **Description**   | Provides the type of the deepest scalar element contained within a supported value or recursively nested container. Supports C-style arrays, `std::array`, and `std::vector`. |
| **Precondition**  | `T` must be a supported value or container type. |
| **Postcondition** | The nested container structure is recursively inspected until the deepest scalar element type is reached. |
| **Returns**       | The deepest scalar element type through the nested `type` member. |

------------------------------------------------------------------------

# execution

## functions

### for_each

| Field             | Description |
| :---------------- | :---------- |
| **Namespace**     | `cpp_tools::execution::functions` |
| **Header**        | `for_each(T& value, F&& f)`<br>`for_each(const T& value, F&& f)`<br>`for_each(T(&arr)[N], F&& f)`<br>`for_each(const T(&arr)[N], F&& f)`<br>`for_each(std::array<T, N>& arr, F&& f)`<br>`for_each(const std::array<T, N>& arr, F&& f)`<br>`for_each(std::vector<T>& arr, F&& f)`<br>`for_each(const std::vector<T>& arr, F&& f)` |
| **Parameters**    | `value` / `arr` — Value or container to process.<br>`f` — Callable object applied to each scalar element. |
| **Description**   | Recursively traverses the provided value or supported container and applies the specified callable object to each scalar element. Supports scalar values, C-style arrays, `std::array`, and `std::vector`, including arbitrarily nested containers and arrays. Both mutable and const inputs are supported. |
| **Precondition**  | `f` must be callable with the scalar elements reached during traversal. |
| **Postcondition** | The callable object is invoked exactly once for each scalar element. Mutable inputs may be modified by the callable, while const inputs remain unchanged. |
| **Returns**       | None. |

------------------------------------------------------------------------

# rendering

## functions

### print

| Field             | Description |
| :---------------- | :---------- |
| **Namespace**     | `cpp_tools::rendering::functions` |
| **Header**        | `print(const T& value, const std::string& delimiter = ", ")`<br>`print(const Container& container, const std::string& delimiter = ", ")`<br>`print(const T(&array)[N], const std::string& delimiter = ", ")` |
| **Parameters**    | `value` — Value to be printed when it is not a container, C-style array, or `std::string`.<br>`container` — Container-like object supporting `std::begin` and `std::end`.<br>`array` — C-style array to be printed recursively.<br>`delimiter` — String inserted between adjacent elements of containers and arrays. Defaults to `", "`. |
| **Description**   | Prints a value to `std::cout` according to its type. Non-container values are printed directly, `std::string` values are enclosed in double quotation marks, containers are enclosed in `{ }`, and C-style arrays are enclosed in `[ ]`. Nested containers and arrays are processed recursively. |
| **Precondition**  | Non-container values must support stream insertion through `operator<<`. Container elements and C-style array elements must be supported by an applicable `print` overload. Container-like objects must support `std::begin` and `std::end`. |
| **Postcondition** | The input value remains unchanged. Its serialized representation is written to `std::cout`, with nested containers and arrays recursively processed. |
| **Returns**       | None. Output is written directly to `std::cout`. |


### print_matrix

| Field             | Description |
| :---------------- | :---------- |
| **Namespace**     | `cpp_tools::rendering::functions` |
| **Header**        | `print_matrix(const T(&matrix)[M][N], const std::string& delimiter = ", ")` |
| **Parameters**    | `matrix` — Two-dimensional C-style array to be printed.<br>`delimiter` — String inserted between adjacent elements in each row. Defaults to `", "`. |
| **Description**   | Prints a two-dimensional C-style array row by row. Elements within each row are separated by the specified delimiter. |
| **Precondition**  | `matrix` must contain at least one column (`N > 0`), and its element type `T` must support stream insertion through `operator<<`. |
| **Postcondition** | The matrix remains unchanged. Each element is printed once, adjacent elements are separated by `delimiter`, and each row except the last is followed by a newline. |
| **Returns**       | None. Output is written directly to `std::cout`. |


### print_matrix_aligned

| Field             | Description |
| :---------------- | :---------- |
| **Namespace**     | `cpp_tools::rendering::functions` |
| **Header**        | `print_matrix_aligned(const Mat& matrix)` |
| **Parameters**    | `matrix` — Two-dimensional matrix-like object whose dimensions can be determined by `cpp_tools::retrieval::functions::size` and whose elements can be accessed using `operator[]`. |
| **Description**   | Prints a two-dimensional matrix with its columns aligned according to the widest formatted element. Each row is enclosed in `[ ]`, and adjacent elements are separated by `", "`. |
| **Precondition**  | `matrix` must contain at least one row, each row must support indexed access, `cpp_tools::retrieval::functions::size` must support the matrix and its rows, and the element type must support stream insertion through `operator<<`. |
| **Postcondition** | The matrix remains unchanged. Each element is printed once and right-aligned according to the maximum formatted width of all elements. Each row is enclosed in `[ ]` and followed by a newline. |
| **Returns**       | None. Output is written directly to `std::cout`. |


------------------------------------------------------------------------

# validation

## constants

### video_file_extensions

| Field | Description |
| :--- | :--- |
| **Namespace** | `cpp_tools::validation::constants` |
| **Header** | `inline const std::unordered_set<std::string_view> video_file_extensions` |
| **Parameters** | None. |
| **Description** | Provides a predefined collection of supported video file extensions. The extensions are stored without leading dots and are represented using lowercase characters. |
| **Precondition** | None. |
| **Postcondition** | None. |
| **Exceptions** | None. |
| **Returns** | None. |


## functions

### is_video_file_extension

| Field | Description |
| :--- | :--- |
| **Namespace** | `cpp_tools::validation::functions` |
| **Header** | `bool is_video_file_extension(std::string_view extension)` |
| **Parameters** | `extension` — File extension to be checked. Accepts an extension with or without a single leading dot. |
| **Description** | Determines whether the specified file extension belongs to the predefined collection of supported video file extensions. The comparison is case-insensitive. |
| **Precondition** | None. |
| **Postcondition** | None. |
| **Exceptions** | May throw `std::bad_alloc` or `std::length_error` during temporary string allocation. |
| **Returns** | `true` if the specified extension matches an entry in `video_file_extensions` after removing one optional leading dot and converting uppercase ASCII letters to lowercase; otherwise, `false`. |

------------------------------------------------------------------------