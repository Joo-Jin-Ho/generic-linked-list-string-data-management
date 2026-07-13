# Generic Linked List String Data Management
Implementation of a generic linked list for string data management using C

구체적인 자료구조 구현 과정과 실행 결과는 report.pdf에 첨부하였습니다.

텍스트 파일에 저장된 문자열 데이터를 Linked List에 동적으로 저장하고, 원하는 데이터를 탐색·검색·삭제하는 기능을 C 언어로 구현한 프로젝트입니다. 각 노드는 next 포인터와 문자열 데이터를 함께 저장하도록 구성하였으며, malloc(sizeof(node) + width) 방식으로 노드와 실제 데이터 공간을 한 번에 동적 할당하였습니다.

함수 포인터를 이용한 비교 함수와 범용 자료형 포인터인 void*를 적용하여 특정 문자열에 종속되지 않는 Generic Linked List 구조를 구현하였습니다. 또한 순차 탐색을 통해 특정 문자로 시작하는 문자열을 출력하고, 검색과 삭제 기능을 수행한 뒤 모든 동적 메모리를 해제하도록 설계하였습니다.

# 🚀 프로젝트 개요
본 프로젝트는 name.txt 파일에서 문자열 데이터를 읽어 Generic Linked List에 순서대로 저장하고 관리하는 프로그램입니다. 입력된 문자열은 각각의 노드에 저장되며, 리스트 전체 출력, 특정 문자로 시작하는 문자열 탐색, 특정 문자열 검색 및 삭제 기능을 제공합니다.

리스트 탐색은 Head Node의 다음 노드부터 시작하여 마지막 노드까지 순차적으로 진행됩니다. llv_search()와 llv_delete()는 함수 포인터로 전달된 비교 함수 name_cmp()를 이용해 문자열을 비교하며, 검색 대상이 일치하면 해당 데이터의 주소를 반환하거나 리스트에서 노드를 제거합니다.

프로그램 종료 시에는 free_list()를 이용해 Head Node를 포함한 모든 노드를 순서대로 해제하여 메모리 누수를 방지하도록 구현하였습니다. 보고서 5페이지의 실행 결과에서는 k로 시작하는 kathy, kelvin을 탐색하고, kathy 삭제 후 kelvin만 남는 과정을 확인할 수 있습니다.

# 특징
Generic Linked List : void*와 데이터 크기 width를 이용한 범용 데이터 저장 구조

Dynamic Memory Allocation : 노드와 실제 데이터 공간을 함께 동적 할당

Sequential Search : 리스트를 처음부터 끝까지 탐색하여 조건에 맞는 문자열 검색

Function Pointer : FCMP 비교 함수 포인터를 활용한 범용 검색 및 삭제

File I/O : name.txt에서 문자열을 읽어 리스트에 저장

Memory Management : 삭제된 노드와 전체 리스트의 동적 메모리를 안전하게 해제

# 주요 함수
init_list() : Head Node를 동적 할당하고 next를 NULL로 설정하여 빈 Linked List를 생성합니다.

llv_insert() : 새로운 노드와 데이터 공간을 동적 할당한 뒤, 문자열을 복사하여 리스트의 마지막에 연결합니다.

llv_search() : 함수 포인터로 전달된 비교 함수를 이용해 원하는 문자열을 순차적으로 탐색합니다.

llv_delete() : 삭제할 노드와 이전 노드를 함께 추적하여 리스트 연결을 유지한 상태로 해당 노드를 제거합니다.

print_starting_with() : 각 노드의 문자열 첫 글자를 검사하여 특정 문자로 시작하는 문자열만 출력합니다.

free_list() : Head Node부터 마지막 노드까지 순차적으로 메모리를 해제합니다.
